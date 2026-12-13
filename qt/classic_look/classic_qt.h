// Classic Look for Qt 6 Widgets: Mode, Theme and Color as a QPalette, saved settings and menus.
// The palette reaches every widget that follows it, which the Fusion style does. Native styles on
// Windows and macOS only partly follow a palette. Bevels and gradients need a QProxyStyle (not included).
#pragma once

#include "classic_core.h"

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QStyledItemDelegate>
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

// Paints a selection highlight from selectionLook(): flat when the style has no gradient, otherwise a gradient with an
// outline; gel adds a light line along the top and glass a gloss over the upper half and a rim just inside the edge.
// active = false is a list without focus. Use it from your own delegates and views, or use SelectionDelegate.
inline void paintSelection (QPainter& painter, QRectF area, const Palette& p, bool active = true)
{
    const auto look = selectionLook (p, active);
    painter.save();
    painter.setRenderHint (QPainter::Antialiasing, true);
    if (! look.hasGradient && ! look.hasOutline && look.glossAlpha <= 0.0f && look.rimAlpha <= 0.0f)
    {
        painter.fillRect (area, toQColor (look.top));
        painter.restore();
        return;
    }
    const QRectF box = area.adjusted (0.5, 0.5, -0.5, -0.5);
    const qreal corner = std::min<qreal> (look.radius, box.height() / 2);
    QLinearGradient gradient (box.topLeft(), box.bottomLeft());
    gradient.setColorAt (0, toQColor (look.top));
    gradient.setColorAt (1, toQColor (look.bottom));
    painter.setPen (Qt::NoPen);
    painter.setBrush (gradient);
    painter.drawRoundedRect (box, corner, corner);
    if (look.glossAlpha > 0.0f)
    {
        painter.setBrush (QColor (255, 255, 255, int (std::lround (look.glossAlpha * 255))));
        painter.drawRoundedRect (QRectF (box.topLeft(), QSizeF (box.width(), box.height() / 2)), corner, corner);
    }
    if (look.rimAlpha > 0.0f)
    {
        const QColor white (255, 255, 255, int (std::lround (look.rimAlpha * 255)));
        if (p.style == Style::Glass)
        {
            painter.setPen (QPen (white, 1)); painter.setBrush (Qt::NoBrush);
            painter.drawRoundedRect (box.adjusted (1, 1, -1, -1), std::max<qreal> (0, corner - 1), std::max<qreal> (0, corner - 1));
        }
        else painter.fillRect (QRectF (box.left() + corner, box.top() + 1, box.width() - 2 * corner, 1), white);
    }
    if (look.hasOutline)
    {
        painter.setPen (QPen (toQColor (look.outline), 1)); painter.setBrush (Qt::NoBrush);
        painter.drawRoundedRect (box, corner, corner);
    }
    painter.restore();
}

// The background of a list, text field, menu or similar: the window colour with a shadow just inside the top edge in gel
// and glass (stronger on dark palettes), so it reads as sunken.
inline void paintFieldBackground (QPainter& painter, QRectF area, const Palette& p)
{
    painter.fillRect (area, toQColor (p.window));
    const float shade = fieldShade (p);
    if (shade <= 0.0f) return;
    QLinearGradient gradient (area.topLeft(), area.topLeft() + QPointF (0, 6));
    gradient.setColorAt (0, QColor (0, 0, 0, int (std::lround (shade * 255))));
    gradient.setColorAt (1, QColor (0, 0, 0, 0));
    painter.fillRect (QRectF (area.topLeft(), QSizeF (area.width(), std::min<qreal> (6, area.height()))), gradient);
}

// An item delegate that draws selected rows with paintSelection (muted when the view does not have focus).
// Set it on any item view: view->setItemDelegate (new classic::SelectionDelegate (view)). It uses the palette of the
// current choice, so call setPalette () when the choice changes.
class SelectionDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    void setPalette (const Palette& p) { palette = p; }

    void paint (QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        QStyleOptionViewItem opt (option);
        initStyleOption (&opt, index);
        const bool selected = opt.state & QStyle::State_Selected;
        const bool active = opt.state & QStyle::State_Active;
        if (selected)
        {
            paintSelection (*painter, opt.rect, palette, active);
            opt.state &= ~QStyle::State_Selected;
            opt.palette.setColor (QPalette::Text, toQColor (active ? palette.selectionText : palette.text));
        }
        QStyledItemDelegate::paint (painter, opt, index);
    }

private:
    Palette palette = makePalette ("bevel", false);
};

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
