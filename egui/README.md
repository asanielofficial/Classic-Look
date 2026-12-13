# Classic Look for Rust and egui

The core has no dependencies. The `egui` feature adds an adapter for egui 0.38. egui draws flat shapes, so bevels and gradients are not reproduced.

```toml
classic-look = { path = "classic-look/egui", features = ["egui"] }
```

```rust
use classic_look::{egui_adapter, Registry, ThemeChoice};

let registry = Registry::new();
let mut choice = ThemeChoice::default();                 // keys theme, darkMode, colour when you save it
egui_adapter::apply(&ctx, &registry.palette_for(&choice));

// in a menu:
if egui_adapter::theme_menu(ui, &registry, &mut choice) { /* changed, and applied: save it */ }
```

`Registry` also has `find`, `themes`, `colour_choices`, `add_theme`, `add_colour_choice` and `make_palette`; `with_accent`, `with_colour`
and `contrast_ratio` are free functions. Theme files are not loaded in Rust yet. `src/tokens.rs` and `tests/common/golden.rs` are generated.

```sh
cd egui && cargo test --features egui
```

## Selections and backgrounds

`selection_look (&palette, active)` returns the selection colours and strengths and `effects_of (&palette)` the
gradient and overlay strengths. With the `egui` feature, `paint_selection (painter, rect, &palette, active)` draws the
selection look and `paint_field_background (painter, rect, &palette)` the sunken field background.
