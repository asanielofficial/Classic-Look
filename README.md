# Classic Look

Bevel, Gel and Glass themes for any UI toolkit, as three independent settings:

- **Mode:** Light or Dark
- **Theme:** Bevel, Gel or Glass
- **Color:** Default, Teal, Green, Purple, Red, Orange or Graphite (recolours highlights, title bars and accents)

## Preview

The JUCE module drawing the Themes tab preview for all 42 combinations (3 themes × 2 modes × 7 colors):

![All 42 combinations of Mode, Theme and Color in the JUCE module](docs/images/juce-all-combinations.png)

The web library's demo page: Bevel, Gel and Glass in light and dark, each with the Default and Teal colors.

![Web demo in all three themes, light and dark, with Default and Teal colors](docs/images/web-demo.png)

Selection, menus, tabs, checked controls and backgrounds in each style, light and dark (JUCE module):

![Selection, menus, tabs and backgrounds in the JUCE module](docs/images/selection-and-backgrounds.png)

A custom theme ([`spec/examples/plum.json`](spec/examples/plum.json)) loaded from a JSON file, in light and dark:

![Custom Plum theme in light and dark](docs/images/custom-theme-plum.png)

## Frameworks

Each framework folder is self-contained: copy it into a project, or add this repository as a submodule and point at the folder.

| Folder | Framework | What it has | Tested here |
|---|---|---|---|
| [`juce/`](juce) | JUCE 7 and 8 | Full look and feel for every control, Themes tab, menus, theme files, saved settings | Linux, JUCE 7.0.12 and 8.0.4 |
| [`web/`](web) | Browser / Node (ES modules) | Settings logic, CSS custom properties, controls stylesheet, demo page, theme files | Node 22, Chromium |
| [`qt/`](qt) | Qt 6 Widgets | `QPalette`, saved settings, menus | Qt 6.4, offscreen |
| [`dotnet/`](dotnet) | .NET 8 | Settings logic and palettes (no UI adapter yet) | .NET 8 |
| [`imgui/`](imgui) | Dear ImGui | Style colours, menu | ImGui 1.91.9, no renderer |
| [`egui/`](egui) | Rust, egui 0.38 | Settings logic; egui adapter behind the `egui` feature | Rust 1.97 |

Only JUCE and the web folder draw the bevels and gradients of the three styles. The others apply colours, rounding and borders;
exact bevels need a custom style in those toolkits. Tests ran on Linux only: Windows, macOS, real displays and GitHub Actions are untested.

## Layout

```
spec/       The specification: THEMING.md, themes.json (source of all colours), golden.json, examples/
shared/cpp/ The C++ core used by qt/ and imgui/ (copied into each by tools/generate.py)
tools/      generate.py: writes every framework's built-in colours from spec/themes.json
juce/ web/ qt/ dotnet/ imgui/ egui/
```

## One source of truth

`spec/themes.json` holds every colour. `python3 tools/generate.py` writes each framework's built-in tokens from it, and
`python3 tools/generate.py --check` fails if any generated file is out of date. The JUCE module keeps its palettes in C++;
its tests check that they match `themes.json`.

The Color setting is computed (hue shifts at constant luminance, contrast checks), so each port reimplements it. `spec/golden.json` is
what keeps them honest: the JUCE module writes the palette for every theme, mode and colour (42 palettes, 786 colours), and the C++, JavaScript,
C# and Rust ports each reproduce all of them exactly. Regenerate it after changing the maths:

```sh
cd juce && cmake -B build && cmake --build build --target classic_look_golden
xvfb-run -a build/classic_look_golden_artefacts/classic_look_golden ../spec/golden.json   # drop xvfb-run where a display exists
python3 tools/generate.py
```

## Changing a colour or adding a theme or colour

1. Edit `spec/themes.json`, then update the matching palette in `juce/classic_look/classic_LookAndFeel.h` (same position, same id).
2. Regenerate `spec/golden.json` as above, then run `python3 tools/generate.py`.
3. Run each framework's tests (see its README). If a port's golden test fails, its colour maths differs from JUCE's.

Users and apps can also add themes and colours at run time without editing source: JUCE and the web library load files in the
`themes.json` format ([`spec/examples/plum.json`](spec/examples/plum.json)); the other frameworks add them in code.

The `effects` (gloss, highlights, glow, reflections, window gradient) and the selection and background looks are drawn by the JUCE module and the web stylesheet. The
Qt, Dear ImGui, egui and .NET ports take the colours only for now; their draw helpers are still to come.

## Adding a framework

Copy the pattern: add a generator function in `tools/generate.py` for the tokens, port `withColour` from the JUCE module
(it is about 40 lines, and `spec/THEMING.md` section 2 describes it), and test against `spec/golden.json` with a tolerance of zero.
Settings keys are always `theme`, `darkMode` and `colour`.

## License

MIT. See [LICENSE](LICENSE).
