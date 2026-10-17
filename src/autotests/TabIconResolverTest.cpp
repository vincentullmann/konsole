/*
    SPDX-FileCopyrightText: 2026 Konsole Developers

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "../session/TabIconResolver.h"

#include <QTest>

using namespace Konsole;

namespace Konsole
{
class TabIconResolverTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testProfileIconIsShown();
    void testDefaultProfileIconIsHidden();
    void testManualIconBeatsProfileIcon();
    void testManualDefaultIconIsShown();
    void testAutomaticIconBeatsProfileIcon();
    void testManualIconBeatsAutomaticIcon();
    void testOverlaysBeatManualIcon_data();
    void testOverlaysBeatManualIcon();
};
}

void TabIconResolverTest::testProfileIconIsShown()
{
    TabIconSources sources;
    sources.profile = QStringLiteral("fish");

    QCOMPARE(resolveTabIcon(sources), QStringLiteral("fish"));
}

void TabIconResolverTest::testDefaultProfileIconIsHidden()
{
    TabIconSources sources;
    sources.profile = QStringLiteral("utilities-terminal");

    QCOMPARE(resolveTabIcon(sources), QString());
}

void TabIconResolverTest::testManualIconBeatsProfileIcon()
{
    TabIconSources sources;
    sources.manual = QStringLiteral("/home/me/icons/python.png");
    sources.profile = QStringLiteral("fish");

    QCOMPARE(resolveTabIcon(sources), QStringLiteral("/home/me/icons/python.png"));
}

void TabIconResolverTest::testManualDefaultIconIsShown()
{
    TabIconSources sources;
    sources.manual = QStringLiteral("utilities-terminal");

    QCOMPARE(resolveTabIcon(sources), QStringLiteral("utilities-terminal"));
}

void TabIconResolverTest::testAutomaticIconBeatsProfileIcon()
{
    TabIconSources sources;
    sources.automatic = QStringLiteral("htop");
    sources.profile = QStringLiteral("fish");

    QCOMPARE(resolveTabIcon(sources), QStringLiteral("htop"));
}

void TabIconResolverTest::testManualIconBeatsAutomaticIcon()
{
    TabIconSources sources;
    sources.manual = QStringLiteral("starred");
    sources.automatic = QStringLiteral("htop");

    QCOMPARE(resolveTabIcon(sources), QStringLiteral("starred"));
}

void TabIconResolverTest::testOverlaysBeatManualIcon_data()
{
    QTest::addColumn<int>("notification");
    QTest::addColumn<bool>("broadcast");
    QTest::addColumn<bool>("readOnly");
    QTest::addColumn<QString>("expected");

    QTest::newRow("bell") << int(Session::Bell) << true << true << QStringLiteral("notifications");
    QTest::newRow("activity") << int(Session::Activity) << true << true << QStringLiteral("dialog-information");
    QTest::newRow("silence") << int(Session::Silence) << true << true << QStringLiteral("system-suspend");
    QTest::newRow("broadcast") << int(Session::NoNotification) << true << true << QStringLiteral("irc-voice");
    QTest::newRow("read-only") << int(Session::NoNotification) << false << true << QStringLiteral("object-locked");
    QTest::newRow("none") << int(Session::NoNotification) << false << false << QStringLiteral("vim");
}

void TabIconResolverTest::testOverlaysBeatManualIcon()
{
    QFETCH(int, notification);
    QFETCH(bool, broadcast);
    QFETCH(bool, readOnly);
    QFETCH(QString, expected);

    TabIconSources sources;
    sources.notification = Session::Notification(notification);
    sources.broadcast = broadcast;
    sources.readOnly = readOnly;
    sources.manual = QStringLiteral("vim");

    QCOMPARE(resolveTabIcon(sources), expected);
}

QTEST_GUILESS_MAIN(Konsole::TabIconResolverTest)

#include "TabIconResolverTest.moc"
