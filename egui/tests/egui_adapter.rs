#![cfg(feature = "egui")]
use classic_look::egui_adapter::*;
use classic_look::*;

#[test]
fn applies_palette_to_context() {
    let registry = Registry::new();
    let ctx = egui::Context::default();
    let choice = ThemeChoice { theme: "glass".into(), dark_mode: true, colour: "green".into() };
    let p = registry.palette_for(&choice);
    apply(&ctx, &p);
    ctx.set_theme(egui::ThemePreference::Dark);
    let v = ctx.global_style().visuals.clone();
    assert_eq!(v.selection.bg_fill, egui::Color32::from_rgb(0x3a, 0x7d, 0x32));
    assert_eq!(v.panel_fill, to_color32(p.face));
    assert!(v.dark_mode);
    assert_eq!(v.widgets.inactive.corner_radius, egui::CornerRadius::same(3));

    let classic = visuals(&registry.make_palette("bevel", false, "default"));
    assert_eq!(classic.widgets.inactive.corner_radius, egui::CornerRadius::same(0));
    assert_eq!(classic.panel_fill, egui::Color32::from_rgb(0xc0, 0xc0, 0xc0));
    assert!(!classic.dark_mode);
}

#[test]
fn menu_draws_in_a_frame() {
    let registry = Registry::new();
    let ctx = egui::Context::default();
    let mut choice = ThemeChoice::default();
    let mut changed = false;
    for _ in 0..2 {
        let mut output = ctx.run_ui(egui::RawInput::default(), |ui| {
            egui::Panel::top("menu").show(ui, |ui| {
                egui::MenuBar::new().ui(ui, |ui| { ui.menu_button("Options", |ui| { changed |= theme_menu(ui, &registry, &mut choice); }); });
            });
        });
        output.textures_delta.clear(); // there is no renderer to upload them
    }
    assert!(!changed && choice == ThemeChoice::default());
}

#[test]
fn selection_and_field_backgrounds_paint() {
    let registry = Registry::new();
    let ctx = egui::Context::default();
    for theme in ["bevel", "gel", "glass"] {
        for dark in [false, true] {
            let p = registry.make_palette(theme, dark, "default");
            let mut output = ctx.run_ui(egui::RawInput::default(), |ui| {
                let painter = ui.painter().clone();
                let rect = egui::Rect::from_min_size(egui::pos2(10.0, 10.0), egui::vec2(120.0, 18.0));
                paint_field_background(&painter, rect.expand(4.0), &p);
                paint_selection(&painter, rect, &p, true);
                paint_selection(&painter, rect.translate(egui::vec2(0.0, 24.0)), &p, false);
            });
            output.textures_delta.clear(); // there is no renderer to upload them
        }
    }
}
