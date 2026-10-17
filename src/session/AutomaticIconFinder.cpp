/*
    SPDX-FileCopyrightText: 2026 Konsole Developers

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "session/AutomaticIconFinder.h"

#include <QFileInfo>
#include <QIcon>
#include <QSet>

#include <KApplicationTrader>
#include <KShell>

namespace Konsole
{
AutomaticIconFinder::AutomaticIconFinder(ThemeLookup hasThemeIcon, ApplicationLookup applicationIcon)
    : _hasThemeIcon(std::move(hasThemeIcon))
    , _applicationIcon(std::move(applicationIcon))
{
}

namespace
{
// The icon of every installed application, by the binary it runs
QHash<QString, QString> applicationIconsByBinary()
{
    QHash<QString, QString> icons;
    QSet<QString> ambiguous;
    const KService::List services = KApplicationTrader::query([](const KService::Ptr &) {
        return true;
    });
    for (const KService::Ptr &service : services) {
        if (service->icon().isEmpty()) {
            continue;
        }
        const QStringList binaries = {
            QFileInfo(KShell::splitArgs(service->exec()).value(0)).fileName(),
            QFileInfo(service->property<QString>(QStringLiteral("TryExec"))).fileName(),
            service->desktopEntryName(),
        };
        for (const QString &binary : binaries) {
            if (binary.isEmpty()) {
                continue;
            }
            // Launchers such as env or flatpak run many applications, so they get no icon
            const auto existing = icons.constFind(binary);
            if (existing == icons.constEnd()) {
                icons.insert(binary, service->icon());
            } else if (*existing != service->icon()) {
                ambiguous.insert(binary);
            }
        }
    }
    for (const QString &binary : std::as_const(ambiguous)) {
        icons.remove(binary);
    }
    return icons;
}
}

AutomaticIconFinder *AutomaticIconFinder::instance()
{
    static AutomaticIconFinder finder(
        [](const QString &iconName) {
            return QIcon::hasThemeIcon(iconName);
        },
        [](const QString &program) {
            // Built on the first program the icon theme has no icon for
            static const QHash<QString, QString> icons = applicationIconsByBinary();
            return icons.value(program);
        });
    return &finder;
}

QString AutomaticIconFinder::iconFor(const QString &program)
{
    const auto cached = _cache.constFind(program);
    if (cached != _cache.constEnd()) {
        return *cached;
    }

    const QString icon = _hasThemeIcon(program) ? program : _applicationIcon(program);
    _cache.insert(program, icon);
    return icon;
}
}
