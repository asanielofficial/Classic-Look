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
    assert_eq!(r.find("nonsense", true).id, "classic");
    assert_eq!(r.make_palette("nonsense", false, "nonsense").id, "classic");
    assert!(is_dark(r.find("luna", true)) && !is_dark(r.find("luna", false)));
    assert!((contrast_ratio(Colour::BLACK, Colour::WHITE) - 21.0).abs() < 0.01);

    assert_eq!(Colour::parse("#80ff0000"), Some(Colour::new(255, 0, 0, 0x80)));
    assert_eq!(Colour::parse("#80ff0000").unwrap().to_hex(), "#80ff0000");
    assert!(Colour::parse("red").is_none() && Colour::parse("#12").is_none() && Colour::parse("#12345g").is_none());

    let mut mine = with_accent(r.find("luna", false), Colour::rgb(0x008080));
    mine.id = "mine".into(); mine.name = "Mine".into();
    let mine_dark = with_accent(r.find("luna", true), Colour::rgb(0x008080));
    r.add_theme(mine, mine_dark);
    assert!(r.contains("mine") && r.find("mine", true).name == "Mine");

    r.add_colour_choice(ColourChoice { id: "pink".into(), name: "Pink".into(), colour: Colour::rgb(0xc2185b) });
    assert_eq!(r.make_palette("luna", false, "pink").selection, Colour::rgb(0xc2185b));
    r.add_colour_choice(ColourChoice { id: "default".into(), name: "Hijack".into(), colour: Colour::rgb(0xff0000) });
    assert_eq!(r.colour_choices()[0].name, "Default");

    assert_eq!(ThemeChoice::default(), ThemeChoice { theme: "classic".into(), dark_mode: false, colour: "default".into() });
}
