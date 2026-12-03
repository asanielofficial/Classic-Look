namespace ClassicLook;

/// <summary>8-bit RGBA. An all-zero colour means "not set".</summary>
public readonly record struct Colour(byte R, byte G, byte B, byte A = 255)
{
    public static readonly Colour White = new(255, 255, 255), Black = new(0, 0, 0);
    public static Colour Rgb(uint v) => new((byte) (v >> 16), (byte) (v >> 8), (byte) v);
    public static Colour Argb(uint v) => new((byte) (v >> 16), (byte) (v >> 8), (byte) v, (byte) (v >> 24));

    public bool IsSet => (R | G | B | A) != 0;
    public uint ToArgb() => (uint) A << 24 | (uint) R << 16 | (uint) G << 8 | B;

    /// <summary>"#rrggbb", or "#aarrggbb" if not opaque.</summary>
    public string ToHex() => A == 255 ? $"#{R:x2}{G:x2}{B:x2}" : $"#{A:x2}{R:x2}{G:x2}{B:x2}";

    /// <summary>Parses "#rrggbb" or "#aarrggbb".</summary>
    public static bool TryParse(string? text, out Colour colour)
    {
        colour = default;
        if (text is null || text.Length is not (7 or 9) || text[0] != '#') return false;
        if (!uint.TryParse(text.AsSpan(1), System.Globalization.NumberStyles.AllowHexSpecifier, null, out var v)) return false;
        colour = text.Length == 7 ? Rgb(v) : Argb(v);
        return true;
    }

    /// <summary>t = 0 gives a, t = 1 gives b.</summary>
    public static Colour Mix(Colour a, Colour b, float t)
    {
        byte Ch(int x, int y) => (byte) MathF.Round(x + (y - x) * t, MidpointRounding.AwayFromZero);
        return new(Ch(a.R, b.R), Ch(a.G, b.G), Ch(a.B, b.B), Ch(a.A, b.A));
    }
}
