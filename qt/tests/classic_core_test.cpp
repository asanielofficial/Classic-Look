// Checks the core against golden.inc, the palettes written by the JUCE module.
#include "classic_look/classic_core.h"
#include <cstdio>
#include <cstdlib>
#include <map>

struct GoldenEntry { const char* theme; bool dark; const char* colour; std::map<std::string, std::uint32_t> tokens; };
static const GoldenEntry golden[] = {
#include "golden.inc"
};

static int failures = 0;
#define CHECK(x) do { if (! (x)) { std::printf ("FAIL line %d: %s\n", __LINE__, #x); ++failures; } } while (false)

int main()
{
    using namespace classic;
    int compared = 0, mismatched = 0;
    for (auto& g : golden)
    {
        auto p = makePalette (g.theme, g.dark, g.colour);
        CHECK (p.id == g.theme);
        std::map<std::string, std::uint32_t> got;
        forEachColour (p, [&] (const char* name, Colour c) { if (c.isSet()) got[name] = c.toARGB(); });
        for (auto& [name, value] : g.tokens)
        {
            ++compared;
            if (! got.count (name) || got[name] != value)
            {
                ++mismatched;
                std::printf ("%s %s %s %s: expected %08x, got %08x\n", g.theme, g.dark ? "dark" : "light", g.colour,
                             name.c_str(), value, got.count (name) ? got[name] : 0u);
            }
        }
        CHECK (got.size() == g.tokens.size());
    }
    CHECK (compared > 0 && mismatched == 0);

    CHECK (themes().size() == 3 && colourChoices().size() == 7);
    CHECK (find ("nonsense", true).id == "bevel");
    CHECK (std::abs (contrastRatio (black, white) - 21.0f) < 0.01f);

    // Adding themes and colours
    auto mine = withAccent (find ("gel", false), Colour::rgb (0x008080));
    mine.id = "mine"; mine.name = "Mine";
    auto mineDark = withAccent (find ("gel", true), Colour::rgb (0x008080));
    const auto* held = &find ("bevel", false);
    addTheme (mine, mineDark);
    CHECK (contains ("mine") && find ("mine", true).id == "mine" && held == &find ("bevel", false));
    addColourChoice ({ "pink", "Pink", Colour::rgb (0xc2185b) });
    CHECK (makePalette ("gel", false, "pink").selection == Colour::rgb (0xc2185b));
    CHECK (find ("luna", false).id == "gel" && find ("aero", true).id == "glass" && find ("classic", false).id == "bevel");
    CHECK (contains ("aero") && detail::styleFrom ("luna") == Style::Gel);
    addColourChoice ({ "default", "Hijack", Colour::rgb (0xff0000) });
    CHECK (colourChoices().front().name == "Default");

    std::printf ("%d colours compared, %d mismatched, %d checks failed\n", compared, mismatched, failures);
    return failures == 0 && mismatched == 0 ? 0 : 1;
}
