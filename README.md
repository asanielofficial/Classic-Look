# Classic Look

The theming from [Samplite Explorer](https://github.com/asanielofficial/Samplite-Explorer) and
[VialLauncher](https://github.com/asanielofficial/VialLauncher) as one JUCE module.
Windows Classic, Luna (XP style) and Aero (7 style), each light and dark, drawn the same on every OS.
Works with JUCE 7 and 8.

## Add it to an app

Copy this folder into the project (or add it as a git submodule), then, after JUCE is available:

```cmake
add_subdirectory(classic-look)
target_link_libraries(MyApp PRIVATE classic::classic_look)
```

Apps using `juce_generate_juce_header` get it through `<JuceHeader.h>`. Otherwise:

```cpp
#include <classic_look/classic_look.h>
```

## Use it

```cpp
classic::Look look;           // lives as long as the application
classic::ThemeChoice choice;

juce::LookAndFeel::setDefaultLookAndFeel (&look);
choice.load (settingsFile);   // a juce::PropertiesFile
classic::apply (look, choice);

// in your menu
classic::addMenuItems (menu, choice, darkCmd, themeCmd);
if (classic::handleMenuCommand (command, choice, darkCmd, themeCmd))
{
    classic::apply (look, choice);
    choice.save (settingsFile);
}

// in your Preferences window (needs about 320 px of height)
classic::ThemeTab themesPage { editedChoice, { "kick.wav", "snare.wav", "pad_Am.wav" } };
```

Set `juce::LookAndFeel::setDefaultLookAndFeel (nullptr)` before `look` is destroyed.
Components that cache colours should refresh them in `lookAndFeelChanged()`.
For custom painting use `classic::pal()`, `classic::bevel()`, `classic::raised()` and `classic::font()`.

## Theme format

A theme is a `classic::Palette`: an id, a display name, a style (`bevel`, `luna` or `aero`) and 17 colours,
in this order:

`face, window, text, light, shadow, dark, edge, border, selection, selectionText, title1, title2,
titleText, wave, buttonTop, buttonBottom, hover`

The palettes are in `classic_look/classic_Look.h`. To add a theme, add an entry to **both** the light
and the dark list, at the same position, with the same id.

## Moving an existing app over

1. Delete its `ClassicLook.h` and replace `#include "ClassicLook.h"` as above. `namespace classic`,
   `Look`, `Palette`, `pal()` and the drawing helpers keep their names.
2. Optionally replace the app's `ThemeSample` and Themes page with `classic::ThemeTab`, and the theme
   menu code with `addMenuItems` / `handleMenuCommand`.
3. Saved settings need no change: the keys are still `theme` and `darkMode`.

## Other toolkits

[THEMING.md](THEMING.md) describes the same theming for any toolkit, with values in [themes.json](themes.json).

## Tests

```sh
cmake -B build            # add -DJUCE_DIR=<checkout> to use a local JUCE
cmake --build build
ctest --test-dir build
```

GPL-3.0, as VialLauncher.
