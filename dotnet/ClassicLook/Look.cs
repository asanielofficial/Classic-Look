namespace ClassicLook;

/// <summary>What a selection looks like, as plain colours and numbers any toolkit can draw.</summary>
public readonly record struct SelectionLook(Colour Top, Colour Bottom, Colour Outline, float RimAlpha, float GlossAlpha, float Radius, bool HasOutline, bool HasGradient);

/// <summary>Effects (gradients and overlays), selection looks and field shading, matching the JUCE module exactly.</summary>
public static class Look
{
    /// <summary>The effect values in use, in the order of <see cref="Tokens.EffectNames"/>: the palette's own where set, else its style's.</summary>
    public static float[] EffectsOf(Palette p)
    {
        var result = new float[Tokens.EffectNames.Length];
        for (int i = 0; i < result.Length; ++i) result[i] = p.Fx[i] >= 0.0f ? p.Fx[i] : Tokens.Effects[(int) p.Style][i];
        return result;
    }

    /// <summary>One effect by name (for example "gloss"), or null for an unknown name.</summary>
    public static float? Effect(Palette p, string name) { int i = Array.IndexOf(Tokens.EffectNames, name); return i < 0 ? null : EffectsOf(p)[i]; }

    /// <summary>Sets one of the palette's own effects. Radii are 0 to 32, the rest 0 to 1. Returns false for an unknown name or a bad value.</summary>
    public static bool SetEffect(Palette p, string name, float value)
    {
        int i = Array.IndexOf(Tokens.EffectNames, name);
        if (i < 0 || float.IsNaN(value) || value < 0.0f || value > (name.EndsWith("adius") ? 32.0f : 1.0f)) return false;
        p.Fx[i] = value;
        return true;
    }

    static float Fx(float[] fx, string name) => fx[Array.IndexOf(Tokens.EffectNames, name)];

    public static Colour Darker(Colour c, float amount)
    {
        amount = 1.0f / (1.0f + amount);
        return new((byte) (amount * c.R), (byte) (amount * c.G), (byte) (amount * c.B), c.A);
    }

    /// <summary>The selection colour of a list without focus: muted toward the face colour.</summary>
    public static Colour InactiveSelection(Palette p)
    {
        var (h, s, v) = ColourMath.ToHsb(p.Selection);
        var muted = ColourMath.FromHsb(h, MathF.Min(1.0f, s * 0.3f), v, p.Selection.A);
        return Colour.Mix(muted, p.Face, Fx(EffectsOf(p), "inactiveSelection"));
    }

    /// <summary>The look of a selection; active = false is a list without focus.</summary>
    public static SelectionLook Selection(Palette p, bool active = true)
    {
        var fx = EffectsOf(p);
        float lift = Fx(fx, "selectionLift"), sink = Fx(fx, "selectionSink"), outline = Fx(fx, "selectionOutline");
        var baseColour = active ? p.Selection : InactiveSelection(p);
        float dim = Themes.IsDark(p) ? 0.5f : 1.0f;
        return new(lift > 0.0f ? ColourMath.Brighter(baseColour, lift) : baseColour,
                   sink > 0.0f ? Darker(baseColour, sink) : baseColour,
                   Darker(baseColour, outline * (active ? 1.0f : 0.625f)),
                   Fx(fx, "selectionRim") * dim, Fx(fx, "selectionGloss") * dim, Fx(fx, "radius"),
                   outline > 0.0f, lift > 0.0f || sink > 0.0f);
    }

    /// <summary>The strength (0 to 1) of the shadow just inside the top edge of fields and lists; stronger on dark palettes.</summary>
    public static float FieldShade(Palette p) => MathF.Min(1.0f, Fx(EffectsOf(p), "fieldShade") * (Themes.IsDark(p) ? 3.75f : 1.0f));
}
