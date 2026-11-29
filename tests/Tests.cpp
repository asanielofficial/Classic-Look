#include <classic_look/classic_look.h>
#include <iostream>

static int failures = 0;
#define CHECK(x) do { if (! (x)) { std::cerr << "FAIL line " << __LINE__ << ": " #x "\n"; ++failures; } } while (false)

int main()
{
    juce::ScopedJuceInitialiser_GUI gui;
    using namespace classic;

    CHECK (themes (false).size() == themes (true).size());
    for (size_t i = 0; i < themes().size(); ++i)
    {
        CHECK (juce::String (themes (false)[i].id) == themes (true)[i].id);
        CHECK (! isDark (themes (false)[i]));
        CHECK (isDark (themes (true)[i]));
    }
    CHECK (juce::String (find ("nonsense", true).id) == "classic");

    {
        Look look;
        look.applyTheme ("aero", true);
        CHECK (juce::String (pal().id) == "aero" && isDark (pal()));
        CHECK (look.findColour (juce::Label::textColourId) == pal().text);

        juce::LookAndFeel::setDefaultLookAndFeel (&look);
        apply (look, { "luna", false });
        CHECK (juce::String (pal().id) == "luna" && ! isDark (pal()));

        juce::PopupMenu menu;
        addMenuItems (menu, { "luna", false }, 10, 100);
        CHECK (menu.getNumItems() == 2);

        ThemeChoice edited { "aero", true };
        ThemeTab tab (edited, { "kick.wav", "snare.wav", "pad_Am.wav" });
        tab.setSize (440, 320);
        CHECK (tab.createComponentSnapshot (tab.getLocalBounds()).isValid());
        juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
    }

    juce::TemporaryFile temp (".xml");
    {
        juce::PropertiesFile file (temp.getFile(), {});
        ThemeChoice { "luna", true }.save (file);
        CHECK (file.saveIfNeeded());
    }
    juce::PropertiesFile file (temp.getFile(), {});
    ThemeChoice choice;
    choice.load (file);
    CHECK (choice == (ThemeChoice { "luna", true }));

    CHECK (handleMenuCommand (10, choice, 10, 100) && ! choice.darkMode);
    CHECK (handleMenuCommand (102, choice, 10, 100) && choice.theme == "aero");
    CHECK (! handleMenuCommand (103, choice, 10, 100));
    CHECK (! handleMenuCommand (99, choice, 10, 100));

    std::cout << (failures == 0 ? "All tests passed\n" : "Tests failed\n");
    return failures == 0 ? 0 : 1;
}
