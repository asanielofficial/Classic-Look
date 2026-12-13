namespace ClassicLook;

public enum Style { Bevel, Gel, Glass }

/// <summary>One theme in one mode: 17 required colours and 9 optional ones (unset colours follow the style).</summary>
public sealed class Palette
{
    /// <summary>Token names, in the order of the theme files.</summary>
    public static readonly string[] TokenNames = { "face", "window", "text", "light", "shadow", "dark", "edge", "border", "selection", "selectionText", "title1", "title2", "titleText", "wave", "buttonTop", "buttonBottom", "hover", "buttonOutline", "hoverTop", "hoverBottom", "closeButton", "titleButton", "titleGlyph", "tooltip", "tooltipText", "tooltipOutline" };

    public string Id { get; set; } = "";
    public string Name { get; set; } = "";
    public Style Style { get; set; }
    public Colour[] Values { get; private set; } = new Colour[26];

    /// <summary>Own effect values in the order of <see cref="Tokens.EffectNames"/>; a negative value means "use the style's default". Read them with <see cref="Look.EffectsOf"/>.</summary>
    public float[] Fx { get; private set; } = Enumerable.Repeat(-1.0f, Tokens.EffectNames.Length).ToArray();

    public Colour Face { get => Values[0]; set => Values[0] = value; }
    public Colour Window { get => Values[1]; set => Values[1] = value; }
    public Colour Text { get => Values[2]; set => Values[2] = value; }
    public Colour Light { get => Values[3]; set => Values[3] = value; }
    public Colour Shadow { get => Values[4]; set => Values[4] = value; }
    public Colour Dark { get => Values[5]; set => Values[5] = value; }
    public Colour Edge { get => Values[6]; set => Values[6] = value; }
    public Colour Border { get => Values[7]; set => Values[7] = value; }
    public Colour Selection { get => Values[8]; set => Values[8] = value; }
    public Colour SelectionText { get => Values[9]; set => Values[9] = value; }
    public Colour Title1 { get => Values[10]; set => Values[10] = value; }
    public Colour Title2 { get => Values[11]; set => Values[11] = value; }
    public Colour TitleText { get => Values[12]; set => Values[12] = value; }
    public Colour Wave { get => Values[13]; set => Values[13] = value; }
    public Colour ButtonTop { get => Values[14]; set => Values[14] = value; }
    public Colour ButtonBottom { get => Values[15]; set => Values[15] = value; }
    public Colour Hover { get => Values[16]; set => Values[16] = value; }
    public Colour ButtonOutline { get => Values[17]; set => Values[17] = value; }
    public Colour HoverTop { get => Values[18]; set => Values[18] = value; }
    public Colour HoverBottom { get => Values[19]; set => Values[19] = value; }
    public Colour CloseButton { get => Values[20]; set => Values[20] = value; }
    public Colour TitleButton { get => Values[21]; set => Values[21] = value; }
    public Colour TitleGlyph { get => Values[22]; set => Values[22] = value; }
    public Colour Tooltip { get => Values[23]; set => Values[23] = value; }
    public Colour TooltipText { get => Values[24]; set => Values[24] = value; }
    public Colour TooltipOutline { get => Values[25]; set => Values[25] = value; }

    /// <summary>The colour with this token name, or null for an unknown name.</summary>
    public Colour? Get(string token) { int i = Array.IndexOf(TokenNames, token); return i < 0 ? null : Values[i]; }

    /// <summary>Sets the colour with this token name. Returns false for an unknown name.</summary>
    public bool Set(string token, Colour colour) { int i = Array.IndexOf(TokenNames, token); if (i < 0) return false; Values[i] = colour; return true; }

    public IEnumerable<(string Name, Colour Value)> Colours() { for (int i = 0; i < TokenNames.Length; ++i) yield return (TokenNames[i], Values[i]); }

    public Palette Clone() { var p = (Palette) MemberwiseClone(); p.Values = (Colour[]) Values.Clone(); p.Fx = (float[]) Fx.Clone(); return p; }
}
