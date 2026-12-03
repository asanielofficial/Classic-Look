// Classic Look for Qt 6 Widgets: Mode, Theme and Color as a QPalette, saved settings and menus.
// The palette reaches every widget that follows it, which the Fusion style does. Native styles on
// Windows and macOS only partly follow a palette. Bevels and gradients need a QProxyStyle (not included).
#pragma once

#include "classic_core.h"

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QMenu>
#include <QPalette>
#include <QSettings>
#include <QStyle>
#include <QStyleFactory>
#include <functional>

namespace classic
{
inline QColor toQColor (Colour c) { return QColor (c.r, c.g, c.b, c.a); }
inline QString toQString (const std::string& s) { return QString::fromStdString (s); }

inline QPalette toQPalette (const Palette& p)
{
    QPalette q;
    auto set = [&q] (QPalette::ColorRole role, Colour c) { q.setColor (role, toQColor (c)); };
    set (QPalette::Window, p.face);              set (QPalette::WindowText, p.text);
    set (QPalette::Base, p.window);              set (QPalette::AlternateBase, p.face);
    set (QPalette::Text, p.text);                set (QPalette::Button, p.face);
    set (QPalette::ButtonText, p.text);          set (QPalette::BrightText, white);
    set (QPalette::Light, p.light);              set (QPalette::Midlight, mix (p.light, p.face, 0.5f));
    set (QPalette::Mid, mix (p.shadow, p.face, 0.5f)); set (QPalette::Dark, p.shadow);
    set (QPalette::Shadow, p.dark);
    set (QPalette::Highlight, p.selection);      set (QPalette::HighlightedText, p.selectionText);
    set (QPalette::Link, p.selection);           set (QPalette::LinkVisited, p.selection);
    set (QPalette::PlaceholderText, mix (p.text, p.window, 0.4f));
    set (QPalette::ToolTipBase, orElse (p.tooltip, isDark (p) ? p.window : Colour::rgb (0xffffe1)));
    set (QPalette::ToolTipText, orElse (p.tooltipText, p.text));
    for (auto role : { QPalette::WindowText, QPalette::Text, QPalette::ButtonText })
        q.setColor (QPalette::Disabled, role, toQColor (mix (p.text, p.face, 0.5f)));
    return q;
}

// Sets the application palette. With useFusion, also switches to the Fusion style so the palette applies everywhere.
inline void apply (const ThemeChoice& choice, bool useFusion = true)
{
    if (useFusion) QApplication::setStyle (QStyleFactory::create ("Fusion"));
    QApplication::setPalette (toQPalette (makePalette (choice)));
}

// Same keys as the JUCE module and the other frameworks.
inline void load (ThemeChoice& choice, const QSettings& s)
{
    choice.theme    = s.value ("theme", toQString (choice.theme)).toString().toStdString();
    choice.darkMode = s.value ("darkMode", choice.darkMode).toBool();
    choice.colour   = s.value ("colour", toQString (choice.colour)).toString().toStdString();
}

inline void save (const ThemeChoice& choice, QSettings& s)
{
    s.setValue ("theme", toQString (choice.theme));
    s.setValue ("darkMode", choice.darkMode);
    s.setValue ("colour", toQString (choice.colour));
}

// Adds "Dark Mode" and the "Theme" and "Color" submenus. Choosing an item updates the choice, applies it
// and calls onChanged (for example to save it). Keep the choice alive as long as the menu.
inline void addMenus (QMenu* menu, ThemeChoice& choice, std::function<void()> onChanged = {})
{
    auto changed = [&choice, onChanged] { apply (choice, false); if (onChanged) onChanged(); };

    auto* dark = menu->addAction ("Dark Mode");
    dark->setCheckable (true);
    dark->setChecked (choice.darkMode);
    QObject::connect (dark, &QAction::toggled, menu, [&choice, changed] (bool on) { choice.darkMode = on; changed(); });

    auto group = [&] (const char* title, const auto& list, const std::string& current, auto set)
    {
        auto* sub = menu->addMenu (title);
        auto* actions = new QActionGroup (sub);
        for (auto& item : list)
        {
            auto* a = sub->addAction (toQString (item.name));
            a->setCheckable (true);
            a->setChecked (item.id == current);
            actions->addAction (a);
            const std::string id = item.id;
            QObject::connect (a, &QAction::triggered, sub, [set, id, changed] { set (id); changed(); });
        }
    };
    group ("Theme", themes(), choice.theme, [&choice] (const std::string& id) { choice.theme = id; });
    group ("Color", colourChoices(), choice.colour, [&choice] (const std::string& id) { choice.colour = id; });
}
} // namespace classic
