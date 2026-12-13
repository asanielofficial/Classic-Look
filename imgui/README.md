# Classic Look for Dear ImGui

Header-only. Sets ImGui's style colours, rounding and borders from the chosen Mode, Theme and Color, and draws a menu.
ImGui draws flat rectangles, so bevels and gradients are not reproduced.

```cmake
add_subdirectory(classic-look/imgui)
target_link_libraries(MyApp PRIVATE classic::imgui)   # Dear ImGui must be available to your target
```

```cpp
#include <classic_look/classic_imgui.h>

classic::ThemeChoice choice;           // load it from your settings
classic::apply (choice);               // after ImGui::CreateContext()

if (ImGui::BeginMenu ("Options"))
{
    if (classic::themeMenuItems (choice)) { /* changed, and applied: save it */ }
    ImGui::EndMenu();
}
```

For your own drawing use `classic::makePalette (choice)` and `classic::toImU32 (palette.selection)`.
The core is shared with the Qt folder; `classic_core.h` and `classic_tokens.h` are generated copies (edit `shared/cpp/`).
Works with ImGui before and after 1.90.9 (the tab colour rename).

```sh
cd imgui && cmake -B build && cmake --build build && ctest --test-dir build --output-on-failure   # fetches ImGui; or -DIMGUI_DIR=<checkout>
```

## Selections and backgrounds

`classic::paintSelection (drawList, min, max, palette, active)` draws the style's selection look and
`classic::paintFieldBackground (drawList, min, max, palette)` the sunken list and field background.
`classic::Selectable (label, selected, flags, size)` is `ImGui::Selectable` drawn with the selection look, muted when
the window does not have focus; it uses the choice last passed to `classic::apply`.
