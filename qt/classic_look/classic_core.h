// Classic Look core: Mode, Theme and Color for any C++ toolkit. No dependencies besides the standard library.
// Ported from the JUCE module so that all frameworks produce the same colours.
// Single source: shared/cpp/classic_core.h. The copies in qt/ and imgui/ are made by tools/generate.py.
#pragma once

#include "classic_tokens.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <string>

namespace classic
{
enum class Style { Bevel, Gel, Glass };

struct Colour
{
    std::uint8_t r = 0, g = 0, b = 0, a = 0;

    constexpr Colour() = default;
    constexpr Colour (std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha = 255)
        : r (red), g (green), b (blue), a (alpha) {}

    static constexpr Colour rgb (std::uint32_t v)  { return { std::uint8_t (v >> 16), std::uint8_t (v >> 8), std::uint8_t (v), 255 }; }
    static constexpr Colour argb (std::uint32_t v) { return { std::uint8_t (v >> 16), std::uint8_t (v >> 8), std::uint8_t (v), std::uint8_t (v >> 24) }; }

    constexpr bool isSet() const { return (r | g | b | a) != 0; } // an all-zero colour means "not set"
    constexpr std::uint32_t toARGB() const { return (std::uint32_t) a << 24 | (std::uint32_t) r << 16 | (std::uint32_t) g << 8 | b; }
    constexpr bool operator== (const Colour& o) const { return toARGB() == o.toARGB(); }
    constexpr bool operator!= (const Colour& o) const { return ! (*this == o); }

    std::string hex() const
    {
        char text[16];
        if (a == 255) std::snprintf (text, sizeof text, "#%02x%02x%02x", r, g, b);
        else          std::snprintf (text, sizeof text, "#%02x%02x%02x%02x", a, r, g, b);
        return text;
    }
};

inline constexpr Colour white { 255, 255, 255, 255 };
inline constexpr Colour black { 0, 0, 0, 255 };

struct Palette
{
    std::string id, name;
    Style style = Style::Bevel;
    Colour face, window, text, light, shadow, dark, edge, border, selection, selectionText,
           title1, title2, titleText, wave, buttonTop, buttonBottom, hover;
    // Optional. Left unset, each follows the style and whether the palette is dark.
    Colour buttonOutline, hoverTop, hoverBottom, closeButton, titleButton, titleGlyph,
           tooltip, tooltipText, tooltipOutline;
    // Optional: the gradients and overlays. A negative value means "use the style's default" (see effectsOf).
    struct Effects
    {
        float radius = -1, titleRadius = -1, gloss = -1, innerHighlight = -1, glow = -1, titleSheen = -1, windowSheen = -1,
              windowGradient = -1, selectionLift = -1, selectionSink = -1, selectionOutline = -1, selectionRim = -1,
              selectionGloss = -1, inactiveSelection = -1, fieldShade = -1;
        // The 15 values in the order of effectNames
        float* at (int i) { return &radius + i; }
        const float* at (int i) const { return &radius + i; }
    } fx;
};
using Effects = Palette::Effects;

// Calls f (name, colour) for every colour, in the order of the theme files.
template <typename P, typename F>
void forEachColour (P& p, F&& f)
{
   #define CLASSIC_COLOUR(m) f (#m, p.m);
    CLASSIC_COLOUR (face)          CLASSIC_COLOUR (window)      CLASSIC_COLOUR (text)
    CLASSIC_COLOUR (light)         CLASSIC_COLOUR (shadow)      CLASSIC_COLOUR (dark)
    CLASSIC_COLOUR (edge)          CLASSIC_COLOUR (border)      CLASSIC_COLOUR (selection)
    CLASSIC_COLOUR (selectionText) CLASSIC_COLOUR (title1)      CLASSIC_COLOUR (title2)
    CLASSIC_COLOUR (titleText)     CLASSIC_COLOUR (wave)        CLASSIC_COLOUR (buttonTop)
    CLASSIC_COLOUR (buttonBottom)  CLASSIC_COLOUR (hover)       CLASSIC_COLOUR (buttonOutline)
    CLASSIC_COLOUR (hoverTop)      CLASSIC_COLOUR (hoverBottom) CLASSIC_COLOUR (closeButton)
    CLASSIC_COLOUR (titleButton)   CLASSIC_COLOUR (titleGlyph)  CLASSIC_COLOUR (tooltip)
    CLASSIC_COLOUR (tooltipText)   CLASSIC_COLOUR (tooltipOutline)
   #undef CLASSIC_COLOUR
}

struct ColourChoice
{
    std::string id, name;
    Colour colour; // unset for "default"
};

struct ThemeChoice
{
    std::string theme = "bevel";
    bool darkMode = false;
    std::string colour = "default";
    bool operator== (const ThemeChoice& o) const { return theme == o.theme && darkMode == o.darkMode && colour == o.colour; }
    bool operator!= (const ThemeChoice& o) const { return ! (*this == o); }
};

// ---------------------------------------------------------------------------------------------
// Colour maths. These follow JUCE's single-precision arithmetic, so results match it exactly.
namespace detail
{
inline int roundToInt (float v) { return (int) std::nearbyint ((double) v); } // halves go to the even number
inline std::uint8_t byteOf (float v) { return (std::uint8_t) roundToInt (v); }

struct HSB { float hue = 0, saturation = 0, brightness = 0; };

inline HSB toHSB (Colour c)
{
    const int r = c.r, g = c.g, b = c.b;
    const int hi = std::max ({ r, g, b }), lo = std::min ({ r, g, b });
    HSB out;
    if (hi > 0)
    {
        out.saturation = (float) (hi - lo) / (float) hi;
        if (out.saturation > 0.0f)
        {
            float hue = 0.0f;
            if (hi != lo)
            {
                const float inv = 1.0f / (float) (hi - lo);
                const float red = (float) (hi - r) * inv, green = (float) (hi - g) * inv, blue = (float) (hi - b) * inv;
                if      (r == hi) hue = blue - green;
                else if (g == hi) hue = 2.0f + red - blue;
                else              hue = 4.0f + green - red;
                hue *= 1.0f / 6.0f;
                if (hue < 0.0f) hue += 1.0f;
            }
            out.hue = hue;
        }
        out.brightness = (float) hi / 255.0f;
    }
    return out;
}

inline Colour fromHSB (float h, float s, float v, std::uint8_t alpha = 255)
{
    v = std::min (255.0f, std::max (0.0f, v * 255.0f));
    const auto intV = byteOf (v);
    if (s <= 0) return { intV, intV, intV, alpha };

    s = std::min (1.0f, s);
    h = ((h - std::floor (h)) * 360.0f) / 60.0f;
    const float f = h - std::floor (h);
    const auto x = byteOf (v * (1.0f - s));
    if (h < 1.0f) return { intV, byteOf (v * (1.0f - (s * (1.0f - f)))), x, alpha };
    if (h < 2.0f) return { byteOf (v * (1.0f - s * f)), intV, x, alpha };
    if (h < 3.0f) return { x, intV, byteOf (v * (1.0f - (s * (1.0f - f)))), alpha };
    if (h < 4.0f) return { x, byteOf (v * (1.0f - s * f)), intV, alpha };
    if (h < 5.0f) return { byteOf (v * (1.0f - (s * (1.0f - f)))), x, intV, alpha };
    return { intV, x, byteOf (v * (1.0f - s * f)), alpha };
}

inline float linear (float v) { return v <= 0.04045f ? v / 12.92f : std::pow ((v + 0.055f) / 1.055f, 2.4f); }
inline float luminance (Colour c)
{
    return 0.2126f * linear ((float) c.r / 255.0f) + 0.7152f * linear ((float) c.g / 255.0f) + 0.0722f * linear ((float) c.b / 255.0f);
}
} // namespace detail

// WCAG contrast ratio, from 1 (none) to 21. 4.5 is the usual minimum for text.
inline float contrastRatio (Colour a, Colour b)
{
    const float x = detail::luminance (a), y = detail::luminance (b);
    return (std::max (x, y) + 0.05f) / (std::min (x, y) + 0.05f);
}

inline float perceivedBrightness (Colour c)
{
    const float r = (float) c.r / 255.0f, g = (float) c.g / 255.0f, b = (float) c.b / 255.0f;
    return std::sqrt (0.241f * (r * r) + 0.691f * (g * g) + 0.068f * (b * b));
}

inline bool isDark (const Palette& p) { return perceivedBrightness (p.face) < 0.5f; }

// 255 - (255 - c) / (1 + amount), per channel
inline Colour brighter (Colour c, float amount)
{
    amount = 1.0f / (1.0f + amount);
    return { (std::uint8_t) (255 - (amount * (255 - c.r))), (std::uint8_t) (255 - (amount * (255 - c.g))),
             (std::uint8_t) (255 - (amount * (255 - c.b))), c.a };
}

// t = 0 gives a, t = 1 gives b
inline Colour mix (Colour a, Colour b, float t)
{
    auto channel = [t] (int x, int y) { return (std::uint8_t) std::lround ((float) x + ((float) y - (float) x) * t); };
    return { channel (a.r, b.r), channel (a.g, b.g), channel (a.b, b.b), channel (a.a, b.a) };
}

inline Colour darker (Colour c, float amount)
{
    amount = 1.0f / (1.0f + amount);
    return { (std::uint8_t) (amount * c.r), (std::uint8_t) (amount * c.g), (std::uint8_t) (amount * c.b), c.a };
}

inline Colour orElse (Colour c, Colour fallback) { return c.isSet() ? c : fallback; }

// Recolours the highlights: selection, its text (black or white, whichever reads better) and wave.
inline Palette withAccent (Palette p, Colour accent)
{
    p.selection = accent;
    p.selectionText = contrastRatio (accent, white) >= contrastRatio (accent, black) ? white : black;
    p.wave = isDark (p) ? brighter (accent, 0.5f) : accent;
    return p;
}

namespace detail
{
// c with another hue, at the same luminance, so it is as light to the eye as before.
inline Colour withHueAtSameLuminance (Colour c, float hue, float saturation)
{
    auto lightness = [] (Colour x) { return contrastRatio (x, black); };
    const float target = lightness (c);
    // Hues that are too dark even at full brightness give up some saturation instead.
    const bool fade = lightness (fromHSB (hue, saturation, 1.0f)) < target;
    auto trial = [=] (float x) { return fade ? fromHSB (hue, saturation * (1.0f - x), 1.0f) : fromHSB (hue, saturation, x); };
    float low = 0.0f, high = 1.0f; // lightness rises with x either way
    for (int i = 0; i < 16; ++i)
    {
        const float mid = (low + high) * 0.5f;
        if (lightness (trial (mid)) < target) low = mid; else high = mid;
    }
    auto out = trial ((low + high) * 0.5f);
    out.a = c.a;
    return out;
}
} // namespace detail

// Gives the highlights, title bar and tinted edges the hue of the colour. Title bars and edges keep
// their own lightness, so a theme keeps its character, and greys stay grey.
inline Palette withColour (const Palette& original, Colour colour)
{
    auto p = withAccent (original, colour);
    const auto hsb = detail::toHSB (colour);
    const float strength = std::min (1.0f, hsb.saturation * 2.0f); // muted for greyish colours
    auto tint = [&] (Colour c) { return detail::withHueAtSameLuminance (c, hsb.hue, detail::toHSB (c).saturation * strength); };
    const bool dark = isDark (original), gel = original.style == Style::Gel, glass = original.style == Style::Glass;

    p.title1 = tint (original.title1);
    p.title2 = tint (original.title2);
    auto worst = [&p] (Colour text) { return std::min (contrastRatio (text, p.title1), contrastRatio (text, p.title2)); };
    if (worst (p.titleText) < 3.0f)
        p.titleText = worst (white) >= worst (black) ? white : black;

    p.border = tint (original.border);
    if (gel || glass)
    {
        const auto outline = gel ? Colour::rgb (dark ? 0x6d8fc2 : 0x24518f) : original.dark;
        p.buttonOutline = tint (orElse (original.buttonOutline, outline));
        const auto button = Colour::rgb (gel ? 0x2f6fea : dark ? 0x46627f : 0xbdd3ea);
        p.titleButton = tint (orElse (original.titleButton, button));
    }
    if (glass) // gel keeps its contrasting hover ring
    {
        p.hover = tint (original.hover);
        p.hoverTop = tint (orElse (original.hoverTop, Colour::rgb (dark ? 0x40637f : 0xeaf6fd)));
        p.hoverBottom = tint (orElse (original.hoverBottom, Colour::rgb (dark ? 0x27465f : 0xa7d9f5)));
    }
    return p;
}

// ---------------------------------------------------------------------------------------------
// Effects: the gradients and overlays that give each style its look. A theme's own values win; the rest come from its style.
static_assert (sizeof (Effects) == sizeof (float) * effectCount, "Effects must have one float per effect name");

inline Effects effectsOf (const Palette& p)
{
    Effects result;
    for (int i = 0; i < effectCount; ++i)
    {
        const float own = *p.fx.at (i);
        *result.at (i) = own >= 0.0f ? own : builtinEffects[(int) p.style][i];
    }
    return result;
}

// What a selection looks like, as plain colours and numbers any toolkit can draw (see "Selection" in spec/THEMING.md):
// the fill gradient, the outline, and the strengths of the white rim and gloss. active = false is a list without focus.
struct SelectionLook
{
    Colour top, bottom, outline;
    float rimAlpha = 0, glossAlpha = 0, radius = 0;
    bool hasOutline = false, hasGradient = false;
};

inline Colour inactiveSelection (const Palette& p)
{
    const auto hsb = detail::toHSB (p.selection);
    const auto muted = detail::fromHSB (hsb.hue, std::min (1.0f, hsb.saturation * 0.3f), hsb.brightness, p.selection.a);
    return mix (muted, p.face, effectsOf (p).inactiveSelection);
}

inline SelectionLook selectionLook (const Palette& p, bool active = true)
{
    const auto fx = effectsOf (p);
    const auto base = active ? p.selection : inactiveSelection (p);
    const float dim = isDark (p) ? 0.5f : 1.0f;
    SelectionLook look;
    look.top = fx.selectionLift > 0.0f ? brighter (base, fx.selectionLift) : base;
    look.bottom = fx.selectionSink > 0.0f ? darker (base, fx.selectionSink) : base;
    look.hasGradient = fx.selectionLift > 0.0f || fx.selectionSink > 0.0f;
    look.hasOutline = fx.selectionOutline > 0.0f;
    look.outline = darker (base, fx.selectionOutline * (active ? 1.0f : 0.625f));
    look.rimAlpha = fx.selectionRim * dim;
    look.glossAlpha = fx.selectionGloss * dim;
    look.radius = fx.radius;
    return look;
}

// The strength of the shadow just inside the top edge of fields and lists (0 to 1); stronger on dark palettes.
inline float fieldShade (const Palette& p) { return std::min (1.0f, effectsOf (p).fieldShade * (isDark (p) ? 3.75f : 1.0f)); }

// ---------------------------------------------------------------------------------------------
// The built-in themes and colours, which can be added to.
namespace detail
{
inline Style styleFrom (const std::string& s)
{
    return (s == "gel" || s == "luna") ? Style::Gel : (s == "glass" || s == "aero") ? Style::Glass : Style::Bevel;
}

inline Palette fromTable (const BuiltinTheme& t, bool dark)
{
    Palette p;
    p.id = t.id;
    p.name = t.name;
    p.style = styleFrom (t.style);
    const auto* v = dark ? t.dark : t.light;
    Colour* slots[] = { &p.face, &p.window, &p.text, &p.light, &p.shadow, &p.dark, &p.edge, &p.border, &p.selection,
                        &p.selectionText, &p.title1, &p.title2, &p.titleText, &p.wave, &p.buttonTop, &p.buttonBottom, &p.hover };
    for (int i = 0; i < 17; ++i) *slots[i] = Colour::rgb (v[i]);
    return p;
}

struct Registry
{
    // Deques keep references valid when themes are added.
    std::deque<Palette> light, dark;
    std::deque<ColourChoice> colours;

    Registry()
    {
        for (auto& t : builtinThemes) { light.push_back (fromTable (t, false)); dark.push_back (fromTable (t, true)); }
        colours.push_back ({ "default", "Default", {} });
        for (auto& c : builtinColours) colours.push_back ({ c.id, c.name, Colour::rgb (c.value) });
    }
};
inline Registry& registry() { static Registry r; return r; }
} // namespace detail

inline const std::deque<Palette>& themes (bool darkMode = false) { return darkMode ? detail::registry().dark : detail::registry().light; }
inline const std::deque<ColourChoice>& colourChoices() { return detail::registry().colours; }

// Ids from earlier versions still work: classic is bevel, luna is gel, aero is glass.
inline std::string canonicalId (const std::string& id)
{
    return id == "classic" ? "bevel" : id == "luna" ? "gel" : id == "aero" ? "glass" : id;
}

// Unknown ids give the first theme.
inline const Palette& find (const std::string& rawId, bool darkMode)
{
    const auto id = canonicalId (rawId);
    for (auto& t : themes (darkMode)) if (t.id == id) return t;
    return themes (darkMode).front();
}

inline bool contains (const std::string& rawId)
{
    const auto id = canonicalId (rawId);
    for (auto& t : themes()) if (t.id == id) return true;
    return false;
}

// Adds a theme, or replaces the one with the same id.
inline void addTheme (const Palette& light, Palette dark)
{
    dark.id = light.id; dark.name = light.name; dark.style = light.style;
    for (bool darkMode : { false, true })
    {
        auto& list = darkMode ? detail::registry().dark : detail::registry().light;
        const auto& source = darkMode ? dark : light;
        bool replaced = false;
        for (auto& t : list) if (t.id == source.id) { t = source; replaced = true; }
        if (! replaced) list.push_back (source);
    }
}

// Adds a colour, or replaces the one with the same id. "default" cannot be changed.
inline void addColourChoice (const ColourChoice& choice)
{
    if (choice.id.empty() || choice.id == "default") return;
    for (auto& c : detail::registry().colours) if (c.id == choice.id) { c = choice; return; }
    detail::registry().colours.push_back (choice);
}

// The palette for all three settings. Unknown ids fall back to the first theme and "default".
inline Palette makePalette (const std::string& theme, bool darkMode, const std::string& colour = "default")
{
    const auto& base = find (theme, darkMode);
    for (auto& c : colourChoices())
        if (c.id == colour && c.colour.isSet())
            return withColour (base, c.colour);
    return base;
}

inline Palette makePalette (const ThemeChoice& choice) { return makePalette (choice.theme, choice.darkMode, choice.colour); }
} // namespace classic
