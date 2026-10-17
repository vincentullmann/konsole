/*
    SPDX-FileCopyrightText: 2026 Konsole Developers

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef AUTOMATICICONFINDER_H
#define AUTOMATICICONFINDER_H

#include <QHash>
#include <QString>

#include <functional>

#include "konsoleprivate_export.h"

namespace Konsole
{
/**
 * Finds the Automatic Icon for a running program: the icon theme icon named
 * after the program, else the icon of a matching installed application.
 * Results are cached per program name.
 */
class KONSOLEPRIVATE_EXPORT AutomaticIconFinder
{
public:
    /** Returns whether the icon theme has an icon named @p iconName */
    using ThemeLookup = std::function<bool(const QString &iconName)>;
    /** Returns the icon of the installed application that runs @p program, or an empty string */
    using ApplicationLookup = std::function<QString(const QString &program)>;

    AutomaticIconFinder(ThemeLookup hasThemeIcon, ApplicationLookup applicationIcon);

    /** The finder using the real icon theme and installed applications */
    static AutomaticIconFinder *instance();

    /** Returns the icon name for @p program, or an empty string if none is found */
    QString iconFor(const QString &program);

private:
    ThemeLookup _hasThemeIcon;
    ApplicationLookup _applicationIcon;
    QHash<QString, QString> _cache;
};
}

#endif
