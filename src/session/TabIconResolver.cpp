/*
    SPDX-FileCopyrightText: 2026 Konsole Developers

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "session/TabIconResolver.h"

#include <QDir>

namespace Konsole
{
QString resolveTabIcon(const TabIconSources &sources)
{
    switch (sources.notification) {
    case Session::Bell:
        return QStringLiteral("notifications");
    case Session::Activity:
        return QStringLiteral("dialog-information");
    case Session::Silence:
        return QStringLiteral("system-suspend");
    default:
        break;
    }
    if (sources.broadcast) {
        return QStringLiteral("irc-voice");
    }
    if (sources.readOnly) {
        return QStringLiteral("object-locked");
    }

    if (!sources.manual.isEmpty()) {
        return sources.manual;
    }
    if (!sources.automatic.isEmpty()) {
        return sources.automatic;
    }
    // The default profile icon is not shown; only an icon the user chose is
    if (sources.profile == QLatin1String("utilities-terminal")) {
        return QString();
    }
    return sources.profile;
}

QIcon iconFromName(const QString &iconName)
{
    if (iconName.isEmpty()) {
        return QIcon();
    }
    // An image file, as chosen with "Browse..." in the icon picker
    if (iconName.startsWith(QLatin1Char('/'))) {
        return QIcon(iconName);
    }
    if (iconName.startsWith(QLatin1String("~/"))) {
        return QIcon(QDir::homePath() + iconName.mid(1));
    }
    return QIcon::fromTheme(iconName);
}
}
