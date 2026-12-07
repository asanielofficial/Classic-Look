namespace ClassicLook;

public sealed record ColourChoice(string Id, string Name, Colour Colour);

/// <summary>The user's three settings. Saved under the keys theme, darkMode and colour, as in the other frameworks.</summary>
public sealed record ThemeChoice(string Theme = "bevel", bool DarkMode = false, string Colour = "default")
{
    public static ThemeChoice Load(string path)
    {
        try
        {
            using var doc = System.Text.Json.JsonDocument.Parse(File.ReadAllText(path));
            var r = doc.RootElement;
            string Text(string key, string fallback) => r.TryGetProperty(key, out var v) && v.ValueKind == System.Text.Json.JsonValueKind.String ? v.GetString()! : fallback;
            bool dark = r.TryGetProperty("darkMode", out var d) && d.ValueKind == System.Text.Json.JsonValueKind.True;
            return new ThemeChoice(Text("theme", "bevel"), dark, Text("colour", "default"));
        }
        catch (Exception e) when (e is IOException or System.Text.Json.JsonException or UnauthorizedAccessException)
        {
            return new ThemeChoice(); // missing or damaged file: defaults
        }
    }

    public void Save(string path) => File.WriteAllText(path,
        System.Text.Json.JsonSerializer.Serialize(new { theme = Theme, darkMode = DarkMode, colour = Colour }));
}

/// <summary>The built-in themes and colours, which can be added to.</summary>
public static class Themes
{
    static readonly List<Palette> light = new(), dark = new();
    static readonly List<ColourChoice> colours = new();

    static Themes()
    {
        foreach (var t in Tokens.Themes) { light.Add(FromTable(t, t.Light)); dark.Add(FromTable(t, t.Dark)); }
        colours.Add(new("default", "Default", default));
        foreach (var c in Tokens.Colours) colours.Add(new(c.Id, c.Name, Colour.Rgb(c.Value)));
    }

    static Palette FromTable(BuiltinTheme t, uint[] values)
    {
        var p = new Palette { Id = t.Id, Name = t.Name, Style = StyleFrom(t.Style) };
        for (int i = 0; i < 17; ++i) p.Values[i] = Colour.Rgb(values[i]);
        return p;
    }

    public static Style StyleFrom(string s) => s is "gel" or "luna" ? Style.Gel : s is "glass" or "aero" ? Style.Glass : Style.Bevel;

    /// <summary>Ids from earlier versions still work: classic is bevel, luna is gel, aero is glass.</summary>
    public static string CanonicalId(string id) => id switch { "classic" => "bevel", "luna" => "gel", "aero" => "glass", _ => id };

    public static IReadOnlyList<Palette> All(bool darkMode = false) => darkMode ? dark : light;
    public static IReadOnlyList<ColourChoice> ColourChoices => colours;
    public static bool Contains(string id) => light.Any(t => t.Id == CanonicalId(id));

    /// <summary>The theme with this id, or the first theme if there is none.</summary>
    public static Palette Find(string id, bool darkMode = false) => All(darkMode).FirstOrDefault(t => t.Id == CanonicalId(id)) ?? All(darkMode)[0];

    /// <summary>Adds a theme, or replaces the one with the same id.</summary>
    public static void AddTheme(Palette lightPalette, Palette darkPalette)
    {
        darkPalette = darkPalette.Clone();
        darkPalette.Id = lightPalette.Id; darkPalette.Name = lightPalette.Name; darkPalette.Style = lightPalette.Style;
        foreach (var (list, source) in new[] { (light, lightPalette), (dark, darkPalette) })
        {
            int i = list.FindIndex(t => t.Id == source.Id);
            if (i >= 0) list[i] = source; else list.Add(source);
        }
    }

    /// <summary>Adds a colour, or replaces the one with the same id. "default" cannot be changed.</summary>
    public static void AddColourChoice(ColourChoice choice)
    {
        if (choice.Id.Length == 0 || choice.Id == "default") return;
        int i = colours.FindIndex(c => c.Id == choice.Id);
        if (i >= 0) colours[i] = choice; else colours.Add(choice);
    }

    public static bool IsDark(Palette p) => ColourMath.PerceivedBrightness(p.Face) < 0.5f;

    static Colour OrElse(Colour c, Colour fallback) => c.IsSet ? c : fallback;

    /// <summary>Recolours the highlights: selection, its text (black or white, whichever reads better) and wave.</summary>
    public static Palette WithAccent(Palette original, Colour accent)
    {
        var p = original.Clone();
        p.Selection = accent;
        p.SelectionText = ColourMath.ContrastRatio(accent, Colour.White) >= ColourMath.ContrastRatio(accent, Colour.Black) ? Colour.White : Colour.Black;
        p.Wave = IsDark(p) ? ColourMath.Brighter(accent, 0.5f) : accent;
        return p;
    }

    /// <summary>Gives the highlights, title bar and tinted edges the hue of the colour. Title bars and edges keep
    /// their own lightness, so a theme keeps its character, and greys stay grey.</summary>
    public static Palette WithColour(Palette original, Colour colour)
    {
        var p = WithAccent(original, colour);
        var (hue, saturation, _) = ColourMath.ToHsb(colour);
        float strength = Math.Min(1.0f, saturation * 2.0f); // muted for greyish colours
        Colour Tint(Colour c) => ColourMath.WithHueAtSameLuminance(c, hue, ColourMath.ToHsb(c).Saturation * strength);
        bool isDark = IsDark(original), gel = original.Style == Style.Gel, glass = original.Style == Style.Glass;

        p.Title1 = Tint(original.Title1);
        p.Title2 = Tint(original.Title2);
        float Worst(Colour text) => Math.Min(ColourMath.ContrastRatio(text, p.Title1), ColourMath.ContrastRatio(text, p.Title2));
        if (Worst(p.TitleText) < 3.0f) p.TitleText = Worst(Colour.White) >= Worst(Colour.Black) ? Colour.White : Colour.Black;

        p.Border = Tint(original.Border);
        if (gel || glass)
        {
            var outline = gel ? Colour.Rgb(isDark ? 0x6d8fc2u : 0x24518fu) : original.Dark;
            p.ButtonOutline = Tint(OrElse(original.ButtonOutline, outline));
            p.TitleButton = Tint(OrElse(original.TitleButton, Colour.Rgb(gel ? 0x2f6feau : isDark ? 0x46627fu : 0xbdd3eau)));
        }
        if (glass) // gel keeps its contrasting hover ring
        {
            p.Hover = Tint(original.Hover);
            p.HoverTop = Tint(OrElse(original.HoverTop, Colour.Rgb(isDark ? 0x40637fu : 0xeaf6fdu)));
            p.HoverBottom = Tint(OrElse(original.HoverBottom, Colour.Rgb(isDark ? 0x27465fu : 0xa7d9f5u)));
        }
        return p;
    }

    /// <summary>The palette for all three settings. Unknown ids fall back to the first theme and "default".</summary>
    public static Palette Make(string theme, bool darkMode = false, string colour = "default")
    {
        var baseTheme = Find(theme, darkMode);
        var choice = colours.FirstOrDefault(c => c.Id == colour && c.Colour.IsSet);
        return choice is null ? baseTheme : WithColour(baseTheme, choice.Colour);
    }

    public static Palette Make(ThemeChoice choice) => Make(choice.Theme, choice.DarkMode, choice.Colour);

    public static float ContrastRatio(Colour a, Colour b) => ColourMath.ContrastRatio(a, b);
}
