//! Classic Look: Mode, Theme and Color. Same results as the JUCE module, tested against its output.
//! The core has no dependencies. Enable the `egui` feature for the egui adapter.

mod tokens;
#[cfg(feature = "egui")]
pub mod egui_adapter;

pub use tokens::{BuiltinColour, BuiltinTheme, EFFECT_COUNT, EFFECT_NAMES};

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Style { Bevel, Gel, Glass }

/// 8-bit RGBA. An all-zero colour means "not set".
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct Colour { pub r: u8, pub g: u8, pub b: u8, pub a: u8 }

impl Colour {
    pub const WHITE: Colour = Colour::new(255, 255, 255, 255);
    pub const BLACK: Colour = Colour::new(0, 0, 0, 255);
    pub const fn new(r: u8, g: u8, b: u8, a: u8) -> Self { Self { r, g, b, a } }
    pub const fn rgb(v: u32) -> Self { Self::new((v >> 16) as u8, (v >> 8) as u8, v as u8, 255) }
    pub const fn argb(v: u32) -> Self { Self::new((v >> 16) as u8, (v >> 8) as u8, v as u8, (v >> 24) as u8) }
    pub fn is_set(&self) -> bool { (self.r | self.g | self.b | self.a) != 0 }
    pub fn to_argb(&self) -> u32 { (self.a as u32) << 24 | (self.r as u32) << 16 | (self.g as u32) << 8 | self.b as u32 }

    /// "#rrggbb", or "#aarrggbb" if not opaque.
    pub fn to_hex(&self) -> String {
        if self.a == 255 { format!("#{:02x}{:02x}{:02x}", self.r, self.g, self.b) }
        else { format!("#{:02x}{:02x}{:02x}{:02x}", self.a, self.r, self.g, self.b) }
    }

    /// Parses "#rrggbb" or "#aarrggbb".
    pub fn parse(text: &str) -> Option<Self> {
        let hex = text.strip_prefix('#')?;
        if !hex.chars().all(|c| c.is_ascii_hexdigit()) { return None; }
        match hex.len() {
            6 => u32::from_str_radix(hex, 16).ok().map(Self::rgb),
            8 => u32::from_str_radix(hex, 16).ok().map(Self::argb),
            _ => None,
        }
    }

    /// t = 0 gives self, t = 1 gives other.
    pub fn mix(self, other: Colour, t: f32) -> Colour {
        let ch = |x: u8, y: u8| (x as f32 + (y as f32 - x as f32) * t).round() as u8;
        Colour::new(ch(self.r, other.r), ch(self.g, other.g), ch(self.b, other.b), ch(self.a, other.a))
    }
}

/// The gradients and overlays that give a style its look. A negative value means "use the style's default", so a theme
/// can change one effect and keep the rest. Strengths run from 0 to 1; radii are in pixels. The 15 values are in the
/// order of `EFFECT_NAMES`.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Effects {
    pub radius: f32, pub title_radius: f32, pub gloss: f32, pub inner_highlight: f32, pub glow: f32, pub title_sheen: f32,
    pub window_sheen: f32, pub window_gradient: f32,
    /// How much lighter the top of a selection is than its colour.
    pub selection_lift: f32,
    /// How much darker the bottom is.
    pub selection_sink: f32,
    /// How much darker than the selection its outline is (0: no outline).
    pub selection_outline: f32,
    /// White along the top (gel) or just inside the edge (glass).
    pub selection_rim: f32,
    /// White over the upper half.
    pub selection_gloss: f32,
    /// How far a selection without focus is mixed toward the face colour.
    pub inactive_selection: f32,
    /// Shadow inside the top edge of fields and lists (stronger on dark palettes).
    pub field_shade: f32,
}

impl Default for Effects { fn default() -> Self { Self::from_array([-1.0; EFFECT_COUNT]) } }

impl Effects {
    /// From the 15 values, in the order of `EFFECT_NAMES`.
    pub const fn from_array(v: [f32; EFFECT_COUNT]) -> Self {
        Self { radius: v[0], title_radius: v[1], gloss: v[2], inner_highlight: v[3], glow: v[4], title_sheen: v[5], window_sheen: v[6],
               window_gradient: v[7], selection_lift: v[8], selection_sink: v[9], selection_outline: v[10], selection_rim: v[11],
               selection_gloss: v[12], inactive_selection: v[13], field_shade: v[14] }
    }
    /// The 15 values, in the order of `EFFECT_NAMES`.
    pub const fn to_array(&self) -> [f32; EFFECT_COUNT] {
        [self.radius, self.title_radius, self.gloss, self.inner_highlight, self.glow, self.title_sheen, self.window_sheen,
         self.window_gradient, self.selection_lift, self.selection_sink, self.selection_outline, self.selection_rim,
         self.selection_gloss, self.inactive_selection, self.field_shade]
    }
}

macro_rules! palette {
    ($(($field:ident, $name:literal)),* $(,)?) => {
        /// One theme in one mode: 17 required colours and 9 optional ones (unset colours follow the style).
        #[derive(Clone, Debug, PartialEq)]
        pub struct Palette {
            pub id: String,
            pub name: String,
            pub style: Style,
            $(pub $field: Colour,)*
            /// Optional: the gradients and overlays. Negative values mean "use the style's default" (see `effects_of`).
            pub fx: Effects,
        }
        impl Palette {
            /// Token names as used in theme files, in order.
            pub const TOKEN_NAMES: &'static [&'static str] = &[$($name),*];
            /// Every colour with its token name.
            pub fn colours(&self) -> Vec<(&'static str, Colour)> { vec![$(($name, self.$field)),*] }
            fn blank(id: &str, name: &str, style: Style) -> Self {
                Self { id: id.into(), name: name.into(), style, $($field: Colour::default()),*, fx: Effects::default() }
            }
        }
    };
}

palette!(
    (face, "face"), (window, "window"), (text, "text"), (light, "light"), (shadow, "shadow"), (dark, "dark"),
    (edge, "edge"), (border, "border"), (selection, "selection"), (selection_text, "selectionText"),
    (title1, "title1"), (title2, "title2"), (title_text, "titleText"), (wave, "wave"),
    (button_top, "buttonTop"), (button_bottom, "buttonBottom"), (hover, "hover"),
    (button_outline, "buttonOutline"), (hover_top, "hoverTop"), (hover_bottom, "hoverBottom"),
    (close_button, "closeButton"), (title_button, "titleButton"), (title_glyph, "titleGlyph"),
    (tooltip, "tooltip"), (tooltip_text, "tooltipText"), (tooltip_outline, "tooltipOutline"),
);

#[derive(Clone, Debug, PartialEq)]
pub struct ColourChoice { pub id: String, pub name: String, pub colour: Colour }

/// The user's three settings. Save them under the keys `theme`, `darkMode` and `colour`, as the other frameworks do.
#[derive(Clone, Debug, PartialEq, Eq)]
pub struct ThemeChoice { pub theme: String, pub dark_mode: bool, pub colour: String }

impl Default for ThemeChoice {
    fn default() -> Self { Self { theme: "bevel".into(), dark_mode: false, colour: "default".into() } }
}

// JUCE's colour maths in single precision, so every framework gives the same results.
mod maths {
    use super::Colour;

    fn round_to_int(v: f32) -> i32 { (v as f64).round_ties_even() as i32 } // JUCE rounds halves to even
    fn byte_of(v: f32) -> u8 { round_to_int(v) as u8 }

    pub fn to_hsb(c: Colour) -> (f32, f32, f32) {
        let (r, g, b) = (c.r as i32, c.g as i32, c.b as i32);
        let (hi, lo) = (r.max(g).max(b), r.min(g).min(b));
        let (mut hue, mut sat, mut bri) = (0.0f32, 0.0f32, 0.0f32);
        if hi > 0 {
            sat = (hi - lo) as f32 / hi as f32;
            if sat > 0.0 && hi != lo {
                let inv = 1.0f32 / (hi - lo) as f32;
                let (red, green, blue) = ((hi - r) as f32 * inv, (hi - g) as f32 * inv, (hi - b) as f32 * inv);
                hue = if r == hi { blue - green } else if g == hi { 2.0 + red - blue } else { 4.0 + green - red };
                hue *= 1.0 / 6.0;
                if hue < 0.0 { hue += 1.0; }
            }
            bri = hi as f32 / 255.0;
        }
        (hue, sat, bri)
    }

    pub fn from_hsb(h: f32, s: f32, v: f32, alpha: u8) -> Colour {
        let v = (v * 255.0).max(0.0).min(255.0);
        let int_v = byte_of(v);
        if s <= 0.0 { return Colour::new(int_v, int_v, int_v, alpha); }
        let s = s.min(1.0);
        let h = ((h - h.floor()) * 360.0) / 60.0;
        let f = h - h.floor();
        let x = byte_of(v * (1.0 - s));
        let up = || byte_of(v * (1.0 - (s * (1.0 - f))));
        let down = || byte_of(v * (1.0 - s * f));
        if h < 1.0 { Colour::new(int_v, up(), x, alpha) }
        else if h < 2.0 { Colour::new(down(), int_v, x, alpha) }
        else if h < 3.0 { Colour::new(x, int_v, up(), alpha) }
        else if h < 4.0 { Colour::new(x, down(), int_v, alpha) }
        else if h < 5.0 { Colour::new(up(), x, int_v, alpha) }
        else { Colour::new(int_v, x, down(), alpha) }
    }

    fn linear(v: f32) -> f32 { if v <= 0.04045 { v / 12.92 } else { ((v + 0.055) / 1.055).powf(2.4) } }
    fn luminance(c: Colour) -> f32 {
        0.2126 * linear(c.r as f32 / 255.0) + 0.7152 * linear(c.g as f32 / 255.0) + 0.0722 * linear(c.b as f32 / 255.0)
    }

    pub fn contrast_ratio(a: Colour, b: Colour) -> f32 {
        let (x, y) = (luminance(a), luminance(b));
        (x.max(y) + 0.05) / (x.min(y) + 0.05)
    }

    pub fn perceived_brightness(c: Colour) -> f32 {
        let (r, g, b) = (c.r as f32 / 255.0, c.g as f32 / 255.0, c.b as f32 / 255.0);
        (0.241 * (r * r) + 0.691 * (g * g) + 0.068 * (b * b)).sqrt()
    }

    pub fn darker(c: Colour, amount: f32) -> Colour {
        let amount = 1.0 / (1.0 + amount);
        let ch = |v: u8| (amount * v as f32) as u8;
        Colour::new(ch(c.r), ch(c.g), ch(c.b), c.a)
    }

    pub fn brighter(c: Colour, amount: f32) -> Colour {
        let amount = 1.0 / (1.0 + amount);
        let ch = |v: u8| (255.0 - (amount * (255 - v as i32) as f32)) as u8;
        Colour::new(ch(c.r), ch(c.g), ch(c.b), c.a)
    }

    // c with another hue, at the same luminance, so it is as light to the eye as before.
    pub fn with_hue_at_same_luminance(c: Colour, hue: f32, saturation: f32) -> Colour {
        let lightness = |x: Colour| contrast_ratio(x, Colour::BLACK);
        let target = lightness(c);
        // Hues that are too dark even at full brightness give up some saturation instead.
        let fade = lightness(from_hsb(hue, saturation, 1.0, 255)) < target;
        let trial = |x: f32| if fade { from_hsb(hue, saturation * (1.0 - x), 1.0, 255) } else { from_hsb(hue, saturation, x, 255) };
        let (mut low, mut high) = (0.0f32, 1.0f32);
        for _ in 0..16 {
            let mid = (low + high) * 0.5;
            if lightness(trial(mid)) < target { low = mid } else { high = mid }
        }
        Colour { a: c.a, ..trial((low + high) * 0.5) }
    }
}

/// WCAG contrast ratio, from 1 (none) to 21. 4.5 is the usual minimum for text.
pub fn contrast_ratio(a: Colour, b: Colour) -> f32 { maths::contrast_ratio(a, b) }

/// True if the palette's face colour is dark.
pub fn is_dark(p: &Palette) -> bool { maths::perceived_brightness(p.face) < 0.5 }

/// a + (b - a) * t per channel in single precision, rounded to the nearest whole number (halves away from zero).
/// t = 0 gives `a`, t = 1 gives `b`.
pub fn mix_colours(a: Colour, b: Colour, t: f32) -> Colour { a.mix(b, t) }

/// A colour darker by `amount`: each channel divided by 1 + amount, truncated.
pub fn darker(c: Colour, amount: f32) -> Colour { maths::darker(c, amount) }

/// A colour lighter by `amount`: 255 - (255 - c) / (1 + amount) per channel.
pub fn brighter(c: Colour, amount: f32) -> Colour { maths::brighter(c, amount) }

/// The effects a palette uses: its own where set (not negative), else its style's defaults.
pub fn effects_of(p: &Palette) -> Effects {
    let defaults = tokens::BUILTIN_EFFECTS[match p.style { Style::Bevel => 0, Style::Gel => 1, Style::Glass => 2 }];
    let own = p.fx.to_array();
    let mut result = defaults;
    for i in 0..EFFECT_COUNT { if own[i] >= 0.0 { result[i] = own[i]; } }
    Effects::from_array(result)
}

/// What a selection looks like, as plain colours and numbers any toolkit can draw: the fill gradient (top to bottom),
/// the outline, and the strengths of the white rim and gloss. Same as the JUCE module's `selectionLook`.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct SelectionLook {
    pub top: Colour, pub bottom: Colour, pub outline: Colour,
    pub rim_alpha: f32, pub gloss_alpha: f32, pub radius: f32,
    pub has_outline: bool, pub has_gradient: bool,
}

/// The colour of a selection in a list that does not have focus: muted, and mixed toward the face colour.
pub fn inactive_selection(p: &Palette) -> Colour {
    let (h, s, v) = maths::to_hsb(p.selection);
    let muted = maths::from_hsb(h, (s * 0.3).min(1.0), v, p.selection.a);
    mix_colours(muted, p.face, effects_of(p).inactive_selection)
}

/// The selection look for a palette. `active` is false for a list or window that does not have focus.
pub fn selection_look(p: &Palette, active: bool) -> SelectionLook {
    let fx = effects_of(p);
    let base = if active { p.selection } else { inactive_selection(p) };
    let dim = if is_dark(p) { 0.5 } else { 1.0 };
    SelectionLook {
        top: if fx.selection_lift > 0.0 { brighter(base, fx.selection_lift) } else { base },
        bottom: if fx.selection_sink > 0.0 { darker(base, fx.selection_sink) } else { base },
        outline: darker(base, fx.selection_outline * if active { 1.0 } else { 0.625 }),
        rim_alpha: fx.selection_rim * dim,
        gloss_alpha: fx.selection_gloss * dim,
        radius: fx.radius,
        has_outline: fx.selection_outline > 0.0,
        has_gradient: fx.selection_lift > 0.0 || fx.selection_sink > 0.0,
    }
}

/// The strength of the shadow just inside the top edge of fields and lists (0 to 1); stronger on dark palettes.
pub fn field_shade(p: &Palette) -> f32 { (effects_of(p).field_shade * if is_dark(p) { 3.75 } else { 1.0 }).min(1.0) }

fn or_else(c: Colour, fallback: Colour) -> Colour { if c.is_set() { c } else { fallback } }

/// Recolours the highlights: selection, its text (black or white, whichever reads better) and wave.
pub fn with_accent(original: &Palette, accent: Colour) -> Palette {
    let mut p = original.clone();
    p.selection = accent;
    p.selection_text = if contrast_ratio(accent, Colour::WHITE) >= contrast_ratio(accent, Colour::BLACK) { Colour::WHITE } else { Colour::BLACK };
    p.wave = if is_dark(&p) { maths::brighter(accent, 0.5) } else { accent };
    p
}

/// Gives the highlights, title bar and tinted edges the hue of the colour. Title bars and edges keep their
/// own lightness, so a theme keeps its character, and greys stay grey.
pub fn with_colour(original: &Palette, colour: Colour) -> Palette {
    let mut p = with_accent(original, colour);
    let (hue, saturation, _) = maths::to_hsb(colour);
    let strength = (saturation * 2.0).min(1.0); // muted for greyish colours
    let tint = |c: Colour| maths::with_hue_at_same_luminance(c, hue, maths::to_hsb(c).1 * strength);
    let dark = is_dark(original);
    let (gel, glass) = (original.style == Style::Gel, original.style == Style::Glass);

    p.title1 = tint(original.title1);
    p.title2 = tint(original.title2);
    let worst = |text: Colour, p: &Palette| contrast_ratio(text, p.title1).min(contrast_ratio(text, p.title2));
    if worst(p.title_text, &p) < 3.0 {
        p.title_text = if worst(Colour::WHITE, &p) >= worst(Colour::BLACK, &p) { Colour::WHITE } else { Colour::BLACK };
    }
    p.border = tint(original.border);
    if gel || glass {
        let outline = if gel { Colour::rgb(if dark { 0x6d8fc2 } else { 0x24518f }) } else { original.dark };
        p.button_outline = tint(or_else(original.button_outline, outline));
        let button = Colour::rgb(if gel { 0x2f6fea } else if dark { 0x46627f } else { 0xbdd3ea });
        p.title_button = tint(or_else(original.title_button, button));
    }
    if glass { // gel keeps its contrasting hover ring
        p.hover = tint(original.hover);
        p.hover_top = tint(or_else(original.hover_top, Colour::rgb(if dark { 0x40637f } else { 0xeaf6fd })));
        p.hover_bottom = tint(or_else(original.hover_bottom, Colour::rgb(if dark { 0x27465f } else { 0xa7d9f5 })));
    }
    p
}

/// The built-in themes and colours, which can be added to.
pub struct Registry { light: Vec<Palette>, dark: Vec<Palette>, colours: Vec<ColourChoice> }

/// Ids from earlier versions still work: classic is bevel, luna is gel, aero is glass.
pub fn canonical_id(id: &str) -> &str {
    match id { "classic" => "bevel", "luna" => "gel", "aero" => "glass", other => other }
}

impl Default for Registry { fn default() -> Self { Self::new() } }

impl Registry {
    pub fn new() -> Self {
        let from_table = |t: &BuiltinTheme, v: &[u32; 17]| {
            let style = match t.style { "gel" | "luna" => Style::Gel, "glass" | "aero" => Style::Glass, _ => Style::Bevel };
            let mut p = Palette::blank(t.id, t.name, style);
            let slots = [&mut p.face, &mut p.window, &mut p.text, &mut p.light, &mut p.shadow, &mut p.dark, &mut p.edge, &mut p.border,
                &mut p.selection, &mut p.selection_text, &mut p.title1, &mut p.title2, &mut p.title_text, &mut p.wave,
                &mut p.button_top, &mut p.button_bottom, &mut p.hover];
            for (slot, value) in slots.into_iter().zip(v) { *slot = Colour::rgb(*value); }
            p
        };
        let mut colours = vec![ColourChoice { id: "default".into(), name: "Default".into(), colour: Colour::default() }];
        colours.extend(tokens::COLOURS.iter().map(|c| ColourChoice { id: c.id.into(), name: c.name.into(), colour: Colour::rgb(c.value) }));
        Self {
            light: tokens::THEMES.iter().map(|t| from_table(t, &t.light)).collect(),
            dark: tokens::THEMES.iter().map(|t| from_table(t, &t.dark)).collect(),
            colours,
        }
    }

    pub fn themes(&self, dark_mode: bool) -> &[Palette] { if dark_mode { &self.dark } else { &self.light } }
    pub fn colour_choices(&self) -> &[ColourChoice] { &self.colours }
    pub fn contains(&self, id: &str) -> bool { let id = canonical_id(id); self.light.iter().any(|t| t.id == id) }

    /// The theme with this id, or the first theme if there is none.
    pub fn find(&self, id: &str, dark_mode: bool) -> &Palette {
        let id = canonical_id(id);
        let list = self.themes(dark_mode);
        list.iter().find(|t| t.id == id).unwrap_or(&list[0])
    }

    /// Adds a theme, or replaces the one with the same id.
    pub fn add_theme(&mut self, light: Palette, mut dark: Palette) {
        dark.id = light.id.clone(); dark.name = light.name.clone(); dark.style = light.style;
        for (list, source) in [(&mut self.light, light), (&mut self.dark, dark)] {
            match list.iter().position(|t| t.id == source.id) { Some(i) => list[i] = source, None => list.push(source) }
        }
    }

    /// Adds a colour, or replaces the one with the same id. "default" cannot be changed.
    pub fn add_colour_choice(&mut self, choice: ColourChoice) {
        if choice.id.is_empty() || choice.id == "default" { return; }
        match self.colours.iter().position(|c| c.id == choice.id) { Some(i) => self.colours[i] = choice, None => self.colours.push(choice) }
    }

    /// The palette for all three settings. Unknown ids fall back to the first theme and "default".
    pub fn make_palette(&self, theme: &str, dark_mode: bool, colour: &str) -> Palette {
        let base = self.find(theme, dark_mode);
        match self.colours.iter().find(|c| c.id == colour && c.colour.is_set()) {
            Some(c) => with_colour(base, c.colour),
            None => base.clone(),
        }
    }

    pub fn palette_for(&self, choice: &ThemeChoice) -> Palette { self.make_palette(&choice.theme, choice.dark_mode, &choice.colour) }
}
