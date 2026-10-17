/*
    SPDX-FileCopyrightText: 2026 Konsole Developers

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "../session/AutomaticIconFinder.h"

#include <QSet>
#include <QTest>

using namespace Konsole;

namespace Konsole
{
class AutomaticIconFinderTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testThemeIconNamedAfterProgram();
    void testApplicationIconWhenThemeHasNone();
    void testThemeIconBeatsApplicationIcon();
    void testUnknownProgramHasNoIcon();
    void testLookupsAreCached();
};
}

namespace
{
// A fake icon theme and set of installed applications
AutomaticIconFinder::ThemeLookup themeWith(const QSet<QString> &icons)
{
    return [icons](const QString &iconName) {
        return icons.contains(iconName);
    };
}

AutomaticIconFinder::ApplicationLookup applicationsWith(const QHash<QString, QString> &iconByProgram)
{
    return [iconByProgram](const QString &program) {
        return iconByProgram.value(program);
    };
}
}

void AutomaticIconFinderTest::testThemeIconNamedAfterProgram()
{
    AutomaticIconFinder finder(themeWith({QStringLiteral("htop"), QStringLiteral("vim")}), applicationsWith({}));

    QCOMPARE(finder.iconFor(QStringLiteral("htop")), QStringLiteral("htop"));
    QCOMPARE(finder.iconFor(QStringLiteral("vim")), QStringLiteral("vim"));
}

void AutomaticIconFinderTest::testApplicationIconWhenThemeHasNone()
{
    // The binary is "code", but the installed application's icon is "vscode"
    AutomaticIconFinder finder(themeWith({QStringLiteral("vscode")}), applicationsWith({{QStringLiteral("code"), QStringLiteral("vscode")}}));

    QCOMPARE(finder.iconFor(QStringLiteral("code")), QStringLiteral("vscode"));
}

void AutomaticIconFinderTest::testThemeIconBeatsApplicationIcon()
{
    AutomaticIconFinder finder(themeWith({QStringLiteral("vim")}), applicationsWith({{QStringLiteral("vim"), QStringLiteral("gvim")}}));

    QCOMPARE(finder.iconFor(QStringLiteral("vim")), QStringLiteral("vim"));
}

void AutomaticIconFinderTest::testUnknownProgramHasNoIcon()
{
    AutomaticIconFinder finder(themeWith({QStringLiteral("vim")}), applicationsWith({{QStringLiteral("code"), QStringLiteral("vscode")}}));

    QCOMPARE(finder.iconFor(QStringLiteral("make")), QString());
}

void AutomaticIconFinderTest::testLookupsAreCached()
{
    int themeLookups = 0;
    int applicationLookups = 0;
    AutomaticIconFinder finder(
        [&themeLookups](const QString &iconName) {
            ++themeLookups;
            return iconName == QLatin1String("htop");
        },
        [&applicationLookups](const QString &) {
            ++applicationLookups;
            return QString();
        });

    for (int i = 0; i < 3; ++i) {
        QCOMPARE(finder.iconFor(QStringLiteral("htop")), QStringLiteral("htop"));
        QCOMPARE(finder.iconFor(QStringLiteral("make")), QString());
    }

    QCOMPARE(themeLookups, 2);
    QCOMPARE(applicationLookups, 1);
}

QTEST_GUILESS_MAIN(Konsole::AutomaticIconFinderTest)

#include "AutomaticIconFinderTest.moc"
