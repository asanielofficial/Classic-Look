namespace ClassicLook;

/// <summary>JUCE's colour maths in single precision, so every framework gives the same results.</summary>
internal static class ColourMath
{
    // JUCE rounds halves to the even number
    public static int RoundToInt(float v) => (int) Math.Round((double) v, MidpointRounding.ToEven);
    static byte ByteOf(float v) => (byte) RoundToInt(v);

    public static (float Hue, float Saturation, float Brightness) ToHsb(Colour c)
    {
        int r = c.R, g = c.G, b = c.B;
        int hi = Math.Max(r, Math.Max(g, b)), lo = Math.Min(r, Math.Min(g, b));
        float hue = 0, sat = 0, bri = 0;
        if (hi > 0)
        {
            sat = (float) (hi - lo) / hi;
            if (sat > 0.0f && hi != lo)
            {
                float inv = 1.0f / (hi - lo);
                float red = (hi - r) * inv, green = (hi - g) * inv, blue = (hi - b) * inv;
                if (r == hi) hue = blue - green;
                else if (g == hi) hue = 2.0f + red - blue;
                else hue = 4.0f + green - red;
                hue *= 1.0f / 6.0f;
                if (hue < 0.0f) hue += 1.0f;
            }
            bri = (float) hi / 255.0f;
        }
        return (hue, sat, bri);
    }

    public static Colour FromHsb(float h, float s, float v, byte alpha = 255)
    {
        v = Math.Min(255.0f, Math.Max(0.0f, v * 255.0f));
        byte intV = ByteOf(v);
        if (s <= 0) return new(intV, intV, intV, alpha);
        s = Math.Min(1.0f, s);
        h = ((h - MathF.Floor(h)) * 360.0f) / 60.0f;
        float f = h - MathF.Floor(h);
        byte x = ByteOf(v * (1.0f - s));
        byte Up() => ByteOf(v * (1.0f - (s * (1.0f - f))));
        byte Down() => ByteOf(v * (1.0f - s * f));
        if (h < 1.0f) return new(intV, Up(), x, alpha);
        if (h < 2.0f) return new(Down(), intV, x, alpha);
        if (h < 3.0f) return new(x, intV, Up(), alpha);
        if (h < 4.0f) return new(x, Down(), intV, alpha);
        if (h < 5.0f) return new(Up(), x, intV, alpha);
        return new(intV, x, Down(), alpha);
    }

    static float Linear(float v) => v <= 0.04045f ? v / 12.92f : MathF.Pow((v + 0.055f) / 1.055f, 2.4f);
    static float Luminance(Colour c) => 0.2126f * Linear(c.R / 255.0f) + 0.7152f * Linear(c.G / 255.0f) + 0.0722f * Linear(c.B / 255.0f);

    /// <summary>WCAG contrast ratio, from 1 (none) to 21. 4.5 is the usual minimum for text.</summary>
    public static float ContrastRatio(Colour a, Colour b)
    {
        float x = Luminance(a), y = Luminance(b);
        return (Math.Max(x, y) + 0.05f) / (Math.Min(x, y) + 0.05f);
    }

    public static float PerceivedBrightness(Colour c)
    {
        float r = c.R / 255.0f, g = c.G / 255.0f, b = c.B / 255.0f;
        return MathF.Sqrt(0.241f * (r * r) + 0.691f * (g * g) + 0.068f * (b * b));
    }

    public static Colour Brighter(Colour c, float amount)
    {
        amount = 1.0f / (1.0f + amount);
        byte Ch(int v) => (byte) (255 - (amount * (255 - v)));
        return new(Ch(c.R), Ch(c.G), Ch(c.B), c.A);
    }

    // c with another hue, at the same luminance, so it is as light to the eye as before.
    public static Colour WithHueAtSameLuminance(Colour c, float hue, float saturation)
    {
        static float Lightness(Colour x) => ContrastRatio(x, Colour.Black);
        float target = Lightness(c);
        // Hues that are too dark even at full brightness give up some saturation instead.
        bool fade = Lightness(FromHsb(hue, saturation, 1.0f)) < target;
        Colour Trial(float x) => fade ? FromHsb(hue, saturation * (1.0f - x), 1.0f) : FromHsb(hue, saturation, x);
        float low = 0.0f, high = 1.0f;
        for (int i = 0; i < 16; ++i)
        {
            float mid = (low + high) * 0.5f;
            if (Lightness(Trial(mid)) < target) low = mid; else high = mid;
        }
        return Trial((low + high) * 0.5f) with { A = c.A };
    }
}
