/*
    SPDX-FileCopyrightText: 2026 Konsole Developers

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef TABICONRESOLVER_H
#define TABICONRESOLVER_H

#include <QIcon>
#include <QString>

#include "konsoleprivate_export.h"
#include "session/Session.h"

namespace Konsole
{
/** Everything that can decide the icon of a Pane, and of the Tab it is the Active Pane of */
struct TabIconSources {
    /** Tab-wide state overlays. A Bell only counts when the profile shows bells. */
    Session::Notification notification = Session::NoNotification;
    bool broadcast = false;
    bool readOnly = false;

    /** Pane Icon sources. Each is an icon theme name or an image file path, or empty. */
    QString manual;
    QString automatic;
    QString profile;
};

/**
 * Returns the icon to show for @p sources, highest first:
 * notification > broadcast > read-only > Manual > Automatic > profile icon.
 * The default profile icon (utilities-terminal) is not shown. Returns an
 * empty string for no icon.
 */
KONSOLEPRIVATE_EXPORT QString resolveTabIcon(const TabIconSources &sources);

/** Returns the icon for @p iconName, an icon theme name or an image file path */
KONSOLEPRIVATE_EXPORT QIcon iconFromName(const QString &iconName);
}

#endif
