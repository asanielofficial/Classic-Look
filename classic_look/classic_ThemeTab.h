// Theme preview and picker.
#pragma once

namespace classic
{
// A miniature window drawn in the theme being considered.
class ThemeSample : public juce::Component
{
public:
    juce::String theme;
    bool dark = false;
    juce::StringArray rows { "First item", "Second item", "Third item" }; // up to three are shown

    void paint (juce::Graphics& g) override
    {
        const auto* p = &find (theme, dark);

        auto r = getLocalBounds();
        g.setColour (p->face);
        g.fillRect (r);
        auto title = r.removeFromTop (22);
        g.setGradientFill (p->style == Style::bevel
                               ? juce::ColourGradient::horizontal (p->title1, 0.0f, p->title2, (float) getWidth())
                               : juce::ColourGradient::vertical (p->title1, 0.0f, p->title2, 22.0f));
        g.fillRect (title);
        g.setFont (font (true));
        g.setColour (p->titleText);
        g.drawText ("Sample window", title.reduced (6, 0), juce::Justification::centredLeft);

        r.reduce (8, 8);
        auto bottom = r.removeFromBottom (24);
        g.setColour (p->window);
        g.fillRect (r);
        bevel (g, r, true, *p);
        auto list = r.reduced (3);
        g.setFont (font());
        for (int i = 0; i < 3 && list.getHeight() >= 16; ++i)
        {
            auto row = list.removeFromTop (16);
            if (i == 1) { g.setColour (p->selection); g.fillRect (row); }
            g.setColour (i == 1 ? p->selectionText : p->text);
            g.drawText (rows[i], row.reduced (4, 0),
                        juce::Justification::centredLeft);
        }
        const auto button = bottom.withTrimmedTop (4).removeFromLeft (70);
        raised (g, button, false, false, *p);
        g.setColour (p->text);
        g.drawText ("Button", button, juce::Justification::centred);
    }
};

// The "Themes" page of a Preferences window. It edits the choice it is given;
// call classic::apply() when the user presses OK or Apply.
class ThemeTab : public juce::Component
{
public:
    explicit ThemeTab (ThemeChoice& choiceToEdit, const juce::StringArray& sampleRows = {})
        : choice (choiceToEdit)
    {
        sample.theme = choice.theme;
        sample.dark = choice.darkMode;
        if (! sampleRows.isEmpty()) sample.rows = sampleRows;

        heading ("Mode");
        for (bool dark : { false, true })
        {
            auto& b = radio (dark ? "Dark" : "Light", 2, choice.darkMode == dark);
            b.onClick = [this, dark] { choice.darkMode = sample.dark = dark; sample.repaint(); };
        }
        heading ("Theme");
        for (auto& t : themes())
        {
            auto& b = radio (t.name, 1, choice.theme == t.id);
            const juce::String id (t.id);
            b.onClick = [this, id] { choice.theme = sample.theme = id; sample.repaint(); };
        }
        addAndMakeVisible (sample);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (12, 10);
        for (auto* c : rows)
        {
            c->setBounds (r.removeFromTop (22));
            r.removeFromTop (2);
        }
        sample.setBounds (r.removeFromTop (130));
    }

private:
    void heading (const juce::String& text)
    {
        auto* l = new juce::Label ({}, text);
        l->setFont (font (true));
        addAndMakeVisible (rows.add (l));
    }

    juce::ToggleButton& radio (const juce::String& text, int group, bool on)
    {
        auto* b = new juce::ToggleButton (text);
        b->setRadioGroupId (group);
        b->setToggleState (on, juce::dontSendNotification);
        addAndMakeVisible (rows.add (b));
        return *b;
    }

    ThemeChoice& choice;
    ThemeSample sample;
    juce::OwnedArray<juce::Component> rows;
};
} // namespace classic
