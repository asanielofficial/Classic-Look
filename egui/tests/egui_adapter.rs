#![cfg(feature = "egui")]
use classic_look::egui_adapter::*;
use classic_look::*;

#[test]
fn applies_palette_to_context() {
    let registry = Registry::new();
    let ctx = egui::Context::default();
    let choice = ThemeChoice { theme: "aero".into(), dark_mode: true, colour: "green".into() };
    let p = registry.palette_for(&choice);
    apply(&ctx, &p);
    ctx.set_theme(egui::ThemePreference::Dark);
    let v = ctx.global_style().visuals.clone();
    assert_eq!(v.selection.bg_fill, egui::Color32::from_rgb(0x3a, 0x7d, 0x32));
    assert_eq!(v.panel_fill, to_color32(p.face));
    assert!(v.dark_mode);
    assert_eq!(v.widgets.inactive.corner_radius, egui::CornerRadius::same(3));

    let classic = visuals(&registry.make_palette("classic", false, "default"));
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
