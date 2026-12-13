using System.Text.Json;
using ClassicLook;

int failures = 0;
void Check(bool ok, string what) { if (!ok) { Console.WriteLine("FAIL: " + what); failures++; } }

var dir = new DirectoryInfo(AppContext.BaseDirectory);
while (dir != null && !File.Exists(Path.Combine(dir.FullName, "spec", "golden.json"))) dir = dir.Parent;
if (dir == null) { Console.WriteLine("spec/golden.json not found"); return 2; }

using var golden = JsonDocument.Parse(File.ReadAllText(Path.Combine(dir.FullName, "spec", "golden.json")));
int compared = 0, mismatched = 0, count = 0, effectsCompared = 0, effectsBad = 0, selectionCompared = 0, selectionBad = 0;
foreach (var g in golden.RootElement.GetProperty("palettes").EnumerateArray())
{
    count++;
    string theme = g.GetProperty("theme").GetString()!, mode = g.GetProperty("mode").GetString()!, colour = g.GetProperty("colour").GetString()!;
    var p = Themes.Make(theme, mode == "dark", colour);
    var expected = g.GetProperty("tokens").EnumerateObject().ToDictionary(t => t.Name, t => t.Value.GetString()!);
    var got = p.Colours().Where(c => c.Value.IsSet).ToDictionary(c => c.Name, c => c.Value.ToHex());
    foreach (var (name, hex) in expected)
    {
        compared++;
        if (!got.TryGetValue(name, out var h) || h != hex) { mismatched++; Console.WriteLine($"{theme} {mode} {colour} {name}: expected {hex}, got {h}"); }
    }
    Check(got.Count == expected.Count, $"{theme} {mode} {colour} token count");

    // Effects and selection looks
    var fx = Look.EffectsOf(p);
    foreach (var e in g.GetProperty("effects").EnumerateObject())
    {
        effectsCompared++;
        if (Math.Abs(Look.Effect(p, e.Name)!.Value - (float) e.Value.GetDouble()) > 1e-6f) { effectsBad++; Console.WriteLine($"{theme} {mode} {colour} effect {e.Name}"); }
    }
    Check(g.GetProperty("effects").EnumerateObject().Count() == fx.Length, $"{theme} effect count");
    foreach (var state in new[] { "active", "inactive" })
    {
        var look = Look.Selection(p, state == "active");
        var want = g.GetProperty("selection").GetProperty(state);
        bool ok = look.Top.ToHex() == want.GetProperty("top").GetString() && look.Bottom.ToHex() == want.GetProperty("bottom").GetString()
                  && look.Outline.ToHex() == want.GetProperty("outline").GetString()
                  && Math.Abs(look.RimAlpha - (float) want.GetProperty("rimAlpha").GetDouble()) < 1e-6f
                  && Math.Abs(look.GlossAlpha - (float) want.GetProperty("glossAlpha").GetDouble()) < 1e-6f;
        selectionCompared++;
        if (!ok) { selectionBad++; Console.WriteLine($"{theme} {mode} {colour} selection {state}"); }
    }
}
Check(count == 42 && mismatched == 0, $"golden: {count} palettes, {compared} colours, {mismatched} mismatched");
Check(effectsBad == 0 && effectsCompared == 42 * 15, $"effects: {effectsCompared} values, {effectsBad} mismatched");
Check(selectionBad == 0 && selectionCompared == 84, $"selection looks: {selectionCompared} compared, {selectionBad} mismatched");

Check(Themes.All().Count == 3 && Themes.ColourChoices.Count == 7, "built-ins");
Check(Themes.Find("nonsense", true).Id == "bevel", "unknown theme falls back");
Check(Math.Abs(Themes.ContrastRatio(Colour.Black, Colour.White) - 21.0f) < 0.01f, "contrast");
Check(Colour.TryParse("#80ff0000", out var c) && c == new Colour(255, 0, 0, 0x80) && c.ToHex() == "#80ff0000", "colour parsing");
Check(!Colour.TryParse("red", out _) && !Colour.TryParse("#12", out _), "bad colours rejected");

// Adding themes and colours
var held = Themes.Find("bevel");
var mine = Themes.WithAccent(Themes.Find("gel"), Colour.Rgb(0x008080)); mine.Id = "mine"; mine.Name = "Mine";
Themes.AddTheme(mine, Themes.WithAccent(Themes.Find("gel", true), Colour.Rgb(0x008080)));
Check(Themes.Contains("mine") && Themes.Find("mine", true).Name == "Mine" && ReferenceEquals(held, Themes.Find("bevel")), "AddTheme");
Themes.AddColourChoice(new("pink", "Pink", Colour.Rgb(0xc2185b)));
Check(Themes.Make("gel", false, "pink").Selection == Colour.Rgb(0xc2185b), "AddColourChoice");
Themes.AddColourChoice(new("default", "Hijack", Colour.Rgb(0xff0000)));
Check(Themes.ColourChoices[0].Name == "Default", "default cannot be replaced");

// Saved settings
var path = Path.Combine(Path.GetTempPath(), "classic-look-test-" + Guid.NewGuid() + ".json");
new ThemeChoice("gel", true, "purple").Save(path);
Check(ThemeChoice.Load(path) == new ThemeChoice("gel", true, "purple"), "save and load");
File.WriteAllText(path, "{ not json");
Check(ThemeChoice.Load(path) == new ThemeChoice(), "damaged file gives defaults");
File.Delete(path);
Check(ThemeChoice.Load(path) == new ThemeChoice(), "missing file gives defaults");

Console.WriteLine(failures == 0 ? $"All .NET tests passed ({compared} colours compared)" : $"{failures} failed");
return failures == 0 ? 0 : 1;
