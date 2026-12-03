# Classic Look for Qt 6

Header-only, Qt 6 Widgets. Gives a `QPalette` for the chosen Mode, Theme and Color, saved settings, and menus.
It does not draw bevels or gradients: native styles on Windows and macOS only partly follow a palette, so `apply()` selects Fusion
by default. A `QProxyStyle` for the exact look is not included.

```cmake
add_subdirectory(classic-look/qt)
target_link_libraries(MyApp PRIVATE classic::qt)
```

```cpp
#include <classic_look/classic_qt.h>

classic::ThemeChoice choice;
QSettings settings;
classic::load (choice, settings);
classic::apply (choice);                       // palette (and Fusion style) for the whole application

classic::addMenus (optionsMenu, choice, [&] { classic::save (choice, settings); });
```

The core (`classic_core.h`, no Qt) has `makePalette`, `themes()`, `colourChoices()`, `addTheme`, `addColourChoice`, `withAccent`,
`withColour` and `contrastRatio`. Theme files are not loaded in C++ yet; add themes in code.
`classic_core.h` and `classic_tokens.h` are copies made by `tools/generate.py`; edit `shared/cpp/` instead.

```sh
cd qt && cmake -B build && cmake --build build && ctest --test-dir build --output-on-failure
```
