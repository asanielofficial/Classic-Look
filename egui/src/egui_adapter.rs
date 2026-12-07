//! egui adapter: applies a palette to an egui context, and draws a theme menu.
//! egui draws flat shapes, so bevels and gradients are not reproduced. Colours, rounding and strokes follow the theme.

use crate::{is_dark, Colour, Palette, Registry, Style, ThemeChoice};
use egui::{Color32, Context, CornerRadius, Stroke, Ui, Visuals};

pub fn to_color32(c: Colour) -> Color32 { Color32::from_rgba_unmultiplied(c.r, c.g, c.b, c.a) }

/// The egui visuals for a palette.
pub fn visuals(p: &Palette) -> Visuals {
    let mut v = if is_dark(p) { Visuals::dark() } else { Visuals::light() };
    let flat = p.style == Style::Bevel;
    let col = to_color32;
    let outline = if flat { p.dark } else { p.shadow };
    let radius = if flat { 0 } else { 3 };
    let button = if flat { p.face } else { p.button_bottom };
    let hover = if p.style == Style::Glass && p.hover_top.is_set() { p.hover_top } else if flat { p.face.mix(p.light, 0.5) } else { p.button_top };

    v.override_text_color = Some(col(p.text));
    v.panel_fill = col(p.face);
    v.window_fill = col(p.face);
    v.window_stroke = Stroke::new(1.0, col(outline));
    v.extreme_bg_color = col(p.window);
    v.faint_bg_color = col(p.window.mix(p.face, 0.2));
    v.hyperlink_color = col(p.selection);
    v.selection.bg_fill = col(p.selection);
    v.selection.stroke = Stroke::new(1.0, col(p.selection_text));
    v.window_corner_radius = CornerRadius::same(radius);
    v.menu_corner_radius = CornerRadius::same(radius);

    let set = |w: &mut egui::style::WidgetVisuals, fill: Colour, stroke: Colour| {
        w.bg_fill = col(fill);
        w.weak_bg_fill = col(fill);
        w.bg_stroke = Stroke::new(1.0, col(stroke));
        w.fg_stroke = Stroke::new(1.0, col(p.text));
        w.corner_radius = CornerRadius::same(radius);
    };
    set(&mut v.widgets.noninteractive, p.face, p.shadow);
    set(&mut v.widgets.inactive, button, outline);
    set(&mut v.widgets.hovered, hover, if p.style == Style::Glass { p.hover } else { outline });
    set(&mut v.widgets.active, button.mix(p.shadow, 0.3), outline);
    set(&mut v.widgets.open, button.mix(p.shadow, 0.15), outline);
    v
}

/// Applies the palette to the context (both themes, so it works whatever egui's own light/dark preference is).
pub fn apply(ctx: &Context, p: &Palette) {
    let v = visuals(p);
    ctx.set_visuals_of(egui::Theme::Dark, v.clone());
    ctx.set_visuals_of(egui::Theme::Light, v);
}

/// Draws "Dark Mode" and the "Theme" and "Color" submenus inside a menu. Returns true if the choice changed;
/// it has been applied already. Save it as you like.
pub fn theme_menu(ui: &mut Ui, registry: &Registry, choice: &mut ThemeChoice) -> bool {
    let mut changed = false;
    if ui.checkbox(&mut choice.dark_mode, "Dark Mode").changed() { changed = true; }
    ui.menu_button("Theme", |ui| {
        for t in registry.themes(false) {
            if ui.radio(choice.theme == t.id, &t.name).clicked() && choice.theme != t.id { choice.theme = t.id.clone(); changed = true; }
        }
    });
    ui.menu_button("Color", |ui| {
        for c in registry.colour_choices() {
            if ui.radio(choice.colour == c.id, &c.name).clicked() && choice.colour != c.id { choice.colour = c.id.clone(); changed = true; }
        }
    });
    if changed { apply(ui.ctx(), &registry.palette_for(choice)); }
    changed
}
