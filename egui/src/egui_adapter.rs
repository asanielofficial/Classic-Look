//! egui adapter: applies a palette to an egui context, and draws a theme menu.
//! egui draws flat shapes, so `visuals` reproduces colours, rounding and strokes only. For gradients, use `paint_selection`
//! and `paint_field_background`, which draw the selection and field looks of the palette's style.

use crate::{field_shade, is_dark, selection_look, Colour, Palette, Registry, Style, ThemeChoice};
use egui::{Color32, Context, CornerRadius, Painter, Pos2, Rect, Stroke, StrokeKind, Ui, Visuals};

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

fn white(alpha: f32) -> Color32 { Color32::from_rgba_unmultiplied(255, 255, 255, (alpha.clamp(0.0, 1.0) * 255.0).round() as u8) }

/// Fills a rounded rectangle row by row, so a vertical gradient keeps its rounded corners. `colour_at` gets the
/// position down the rectangle, from 0 at the top to 1 at the bottom, and `rows` limits the fill to the top part.
fn fill_rows(painter: &Painter, rect: Rect, radius: f32, fraction: f32, colour_at: impl Fn(f32) -> Color32) {
    let height = rect.height() * fraction;
    let r = radius.min(rect.height() * 0.5).min(rect.width() * 0.5);
    let count = height.ceil().max(1.0) as i32;
    for i in 0..count {
        let top = rect.top() + i as f32;
        let bottom = (top + 1.0).min(rect.top() + height);
        if bottom <= top { break; }
        let middle = (top + bottom) * 0.5 - rect.top();
        let from_edge = middle.min(rect.height() - middle); // distance to the nearest of the top and bottom edges
        let inset = if r > 0.0 && from_edge < r { r - (r * r - (r - from_edge) * (r - from_edge)).max(0.0).sqrt() } else { 0.0 };
        let t = (middle / rect.height()).clamp(0.0, 1.0);
        painter.rect_filled(Rect::from_min_max(Pos2::new(rect.left() + inset, top), Pos2::new(rect.right() - inset, bottom)), 0.0, colour_at(t));
    }
}

/// Paints a selection highlight over a row, menu item or similar, from `selection_look`: flat when the style has no
/// gradient, otherwise a gradient with rounded corners and an outline; gel adds a light line along the top and glass
/// a gloss over the upper half and a rim just inside the edge. `active` is false for a list without focus.
pub fn paint_selection(painter: &Painter, rect: Rect, palette: &Palette, active: bool) {
    let look = selection_look(palette, active);
    if !look.has_gradient && !look.has_outline && look.gloss_alpha <= 0.0 && look.rim_alpha <= 0.0 {
        painter.rect_filled(rect, 0.0, to_color32(look.top));
        return;
    }
    let area = rect.shrink(0.5);
    let (top, bottom) = (look.top, look.bottom);
    fill_rows(painter, area, look.radius, 1.0, |t| to_color32(top.mix(bottom, t)));
    if look.gloss_alpha > 0.0 {
        fill_rows(painter, area, look.radius, 0.5, |_| white(look.gloss_alpha));
    }
    if look.rim_alpha > 0.0 {
        if palette.style == Style::Glass {
            let r = (look.radius - 1.0).max(0.0) as u8;
            painter.rect_stroke(area.shrink(1.0), CornerRadius::same(r), Stroke::new(1.0, white(look.rim_alpha)), StrokeKind::Inside);
        } else {
            let y = area.top() + 1.5;
            painter.line_segment([Pos2::new(area.left() + look.radius, y), Pos2::new(area.right() - look.radius, y)], Stroke::new(1.0, white(look.rim_alpha)));
        }
    }
    if look.has_outline {
        painter.rect_stroke(area, CornerRadius::same(look.radius.min(area.height() * 0.5) as u8), Stroke::new(1.0, to_color32(look.outline)), StrokeKind::Inside);
    }
}

/// Paints the background of a list, text field, menu or similar: the window colour, with a shadow just inside the top
/// edge in styles that have one (gel and glass), so it reads as sunken. The shadow is stronger on dark palettes.
pub fn paint_field_background(painter: &Painter, rect: Rect, palette: &Palette) {
    painter.rect_filled(rect, 0.0, to_color32(palette.window));
    let shade = field_shade(palette);
    if shade <= 0.0 { return; }
    let depth = 6.0f32.min(rect.height());
    let rows = depth.ceil() as i32;
    for i in 0..rows {
        let top = rect.top() + i as f32;
        let alpha = shade * (1.0 - (i as f32 + 0.5) / depth).max(0.0);
        painter.rect_filled(Rect::from_min_max(Pos2::new(rect.left(), top), Pos2::new(rect.right(), (top + 1.0).min(rect.bottom()))), 0.0,
                            Color32::from_rgba_unmultiplied(0, 0, 0, (alpha.clamp(0.0, 1.0) * 255.0).round() as u8));
    }
}
