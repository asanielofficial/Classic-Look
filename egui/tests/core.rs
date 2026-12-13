use classic_look::*;

#[path = "common/golden.rs"]
mod golden;

#[test]
fn matches_the_juce_palettes_exactly() {
    let registry = Registry::new();
    let mut compared = 0;
    assert_eq!(golden::GOLDEN.len(), 42);
    for (theme, dark, colour, tokens) in golden::GOLDEN {
        let p = registry.make_palette(theme, *dark, colour);
        let got: Vec<(&str, u32)> = p.colours().into_iter().filter(|(_, c)| c.is_set()).map(|(n, c)| (n, c.to_argb())).collect();
        assert_eq!(got.as_slice(), *tokens, "{theme} {dark} {colour}");
        compared += tokens.len();
    }
    assert!(compared > 700);
}

#[test]
fn registry_and_choices() {
    let mut r = Registry::new();
    assert_eq!((r.themes(false).len(), r.colour_choices().len()), (3, 7));
    assert_eq!(r.find("nonsense", true).id, "bevel");
    assert_eq!(r.make_palette("nonsense", false, "nonsense").id, "bevel");
    assert!(is_dark(r.find("gel", true)) && !is_dark(r.find("gel", false)));
    assert!((contrast_ratio(Colour::BLACK, Colour::WHITE) - 21.0).abs() < 0.01);

    assert_eq!(Colour::parse("#80ff0000"), Some(Colour::new(255, 0, 0, 0x80)));
    assert_eq!(Colour::parse("#80ff0000").unwrap().to_hex(), "#80ff0000");
    assert!(Colour::parse("red").is_none() && Colour::parse("#12").is_none() && Colour::parse("#12345g").is_none());

    let mut mine = with_accent(r.find("gel", false), Colour::rgb(0x008080));
    mine.id = "mine".into(); mine.name = "Mine".into();
    let mine_dark = with_accent(r.find("gel", true), Colour::rgb(0x008080));
    r.add_theme(mine, mine_dark);
    assert!(r.contains("mine") && r.find("mine", true).name == "Mine");

    r.add_colour_choice(ColourChoice { id: "pink".into(), name: "Pink".into(), colour: Colour::rgb(0xc2185b) });
    assert_eq!(r.make_palette("gel", false, "pink").selection, Colour::rgb(0xc2185b));
    r.add_colour_choice(ColourChoice { id: "default".into(), name: "Hijack".into(), colour: Colour::rgb(0xff0000) });
    assert_eq!(r.colour_choices()[0].name, "Default");

    assert_eq!(ThemeChoice::default(), ThemeChoice { theme: "bevel".into(), dark_mode: false, colour: "default".into() });
}

#[test]
fn effects_and_selection_looks_match_the_juce_values() {
    let registry = Registry::new();
    assert_eq!(golden::GOLDEN_SELECTION.len(), 42);
    let near = |a: f32, b: f64| (a as f64 - b).abs() < 1e-6;
    let rgb = |c: Colour| c.to_argb() & 0xffffff;
    for (theme, dark, colour, effects, active, inactive) in golden::GOLDEN_SELECTION {
        let label = format!("{theme} {dark} {colour}");
        let p = registry.make_palette(theme, *dark, colour);
        let fx = effects_of(&p).to_array();
        for i in 0..EFFECT_COUNT { assert!(near(fx[i], effects[i]), "{label} {}", EFFECT_NAMES[i]); }
        for (is_active, want) in [(true, active), (false, inactive)] {
            let look = selection_look(&p, is_active);
            assert_eq!((rgb(look.top), rgb(look.bottom), rgb(look.outline)), (want.0, want.1, want.2), "{label} active={is_active}");
            assert!(near(look.rim_alpha, want.3) && near(look.gloss_alpha, want.4), "{label} alphas");
        }
    }
}

#[test]
fn effects_can_be_set_per_theme() {
    let registry = Registry::new();
    let mut p = registry.make_palette("glass", false, "default");
    assert!(selection_look(&p, true).has_gradient && selection_look(&p, true).has_outline);
    p.fx.selection_lift = 0.0; p.fx.selection_sink = 0.0; p.fx.selection_outline = 0.0; p.fx.selection_gloss = 0.0;
    let look = selection_look(&p, true);
    assert!(!look.has_gradient && !look.has_outline && look.gloss_alpha == 0.0 && look.top == look.bottom);
    assert_eq!(effects_of(&p).radius, 3.0); // unset values keep the style's default
    assert_eq!(field_shade(&registry.make_palette("bevel", false, "default")), 0.0);
    assert!(field_shade(&registry.make_palette("gel", true, "default")) > field_shade(&registry.make_palette("gel", false, "default")));
}
