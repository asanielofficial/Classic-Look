// The user's theme choice: saving it, applying it and offering it in a menu.
#pragma once

namespace classic
{
struct ThemeChoice
{
    juce::String theme { "classic" };
    bool darkMode = false;

    // Same keys as Samplite Explorer and VialLauncher, so saved settings carry over.
    void load (juce::PropertiesFile& f)
    {
        theme    = f.getValue ("theme", theme);
        darkMode = f.getBoolValue ("darkMode", darkMode);
    }

    // Does not write to disk; call f.saveIfNeeded() when you want that.
    void save (juce::PropertiesFile& f) const
    {
        f.setValue ("theme", theme);
        f.setValue ("darkMode", darkMode);
    }

    bool operator== (const ThemeChoice& o) const { return theme == o.theme && darkMode == o.darkMode; }
    bool operator!= (const ThemeChoice& o) const { return ! operator== (o); }
};

// Switches the palette and redraws every open window.
inline void apply (Look& look, const ThemeChoice& choice)
{
    look.applyTheme (choice.theme, choice.darkMode);
    auto& desktop = juce::Desktop::getInstance();
    for (int i = desktop.getNumComponents(); --i >= 0;)
    {
        desktop.getComponent (i)->sendLookAndFeelChange();
        desktop.getComponent (i)->repaint();
    }
}

// Adds "Dark Mode" and a "Theme" submenu. Theme items use themeCmd, themeCmd + 1, ...
inline void addMenuItems (juce::PopupMenu& menu, const ThemeChoice& choice, int darkCmd, int themeCmd)
{
    juce::PopupMenu themeMenu;
    int id = themeCmd;
    for (auto& t : themes())
        themeMenu.addItem (id++, t.name, true, choice.theme == t.id);
    menu.addItem (darkCmd, "Dark Mode", true, choice.darkMode);
    menu.addSubMenu ("Theme", themeMenu);
}

// Returns true, and updates choice, if the command was one of the items above.
inline bool handleMenuCommand (int command, ThemeChoice& choice, int darkCmd, int themeCmd)
{
    if (command == darkCmd)
    {
        choice.darkMode = ! choice.darkMode;
        return true;
    }
    const int index = command - themeCmd;
    if (index < 0 || index >= (int) themes().size()) return false;
    choice.theme = themes()[(size_t) index].id;
    return true;
}
} // namespace classic
