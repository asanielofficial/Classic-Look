# Classic Look for .NET

A dependency-free library (`net8.0`) with the palettes, the Color maths and saved settings. There is no WPF or Avalonia adapter yet:
build one by copying each token into a brush resource.

```csharp
using ClassicLook;

var choice = ThemeChoice.Load(settingsPath);           // keys theme, darkMode, colour
Palette p = Themes.Make(choice);                       // for Mode, Theme and Color
foreach (var (name, colour) in p.Colours())            // e.g. ("selection", #3a7d32)
    resources[name] = new SolidColorBrush(Color.FromArgb(colour.A, colour.R, colour.G, colour.B));   // WPF example, untested
choice with { DarkMode = true }.Save(settingsPath);
```

`Themes.All()`, `Themes.ColourChoices`, `Themes.AddTheme`, `Themes.AddColourChoice`, `Themes.WithAccent`, `Themes.WithColour` and
`Themes.ContrastRatio` are the rest of the API. Theme files are not loaded in C# yet. `ClassicLook/Tokens.g.cs` is generated.

```sh
cd dotnet && dotnet run --project ClassicLook.Tests
```

If `dotnet` cannot reach nuget.org (a restricted network), add `-p:RestoreSources=<empty folder>`; the projects have no packages.

## Effects and selection looks

`Look.EffectsOf (palette)` returns the gradient and overlay strengths in use (a palette's own `Fx` values, else its
style's defaults), `Look.Selection (palette, active)` returns the colours and strengths of the selection look
(top, bottom, outline, rim and gloss alpha, radius) for your own drawing code, and `Look.FieldShade (palette)` the
shadow strength for sunken fields. The numbers match the JUCE module exactly; see `spec/THEMING.md`.
