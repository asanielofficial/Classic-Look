// Classic Look for Dear ImGui: Mode, Theme and Color as ImGui style colours, plus a menu.
// ImGui draws flat rectangles, so bevels and gradients are not reproduced. Colours, rounding and
// borders follow the theme. Use classic::pal (...) tokens in your own draw-list code for more.
#pragma once

#include "classic_core.h"

#include <imgui.h>

namespace classic
{
inline ImVec4 toImVec4 (Colour c, float alpha = 1.0f) { return ImVec4 (c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, alpha * c.a / 255.0f); }
inline ImU32 toImU32 (Colour c) { return IM_COL32 (c.r, c.g, c.b, c.a); }

// Fills style.Colors and the border and rounding sizes. Other style fields (padding and so on) are untouched.
inline void applyPalette (ImGuiStyle& style, const Palette& p)
{
    const bool flat = p.style == Style::Bevel;
    const auto popup = flat ? p.face : p.window;
    const auto button = flat ? p.face : p.buttonBottom;
    const auto buttonHover = p.style == Style::Glass ? orElse (p.hoverTop, p.buttonTop) : flat ? mix (p.face, p.light, 0.5f) : p.buttonTop;
    const auto buttonActive = mix (button, p.shadow, 0.3f);
    const auto outline = flat ? p.dark : p.style == Style::Gel ? orElse (p.buttonOutline, p.shadow) : p.shadow;
    const auto grab = mix (p.face, p.shadow, 0.25f);
    auto* c = style.Colors;

    c[ImGuiCol_Text]                  = toImVec4 (p.text);
    c[ImGuiCol_TextDisabled]          = toImVec4 (mix (p.text, p.face, 0.5f));
    c[ImGuiCol_WindowBg]              = toImVec4 (p.face);
    c[ImGuiCol_ChildBg]               = toImVec4 (p.face, 0.0f);
    c[ImGuiCol_PopupBg]               = toImVec4 (popup);
    c[ImGuiCol_Border]                = toImVec4 (outline);
    c[ImGuiCol_BorderShadow]          = toImVec4 (p.face, 0.0f);
    c[ImGuiCol_FrameBg]               = toImVec4 (p.window);
    c[ImGuiCol_FrameBgHovered]        = toImVec4 (mix (p.window, p.selection, 0.12f));
    c[ImGuiCol_FrameBgActive]         = toImVec4 (mix (p.window, p.selection, 0.25f));
    c[ImGuiCol_TitleBg]               = toImVec4 (mix (p.title1, p.face, 0.5f));
    c[ImGuiCol_TitleBgActive]         = toImVec4 (p.title1);
    c[ImGuiCol_TitleBgCollapsed]      = toImVec4 (mix (p.title1, p.face, 0.5f));
    c[ImGuiCol_MenuBarBg]             = toImVec4 (p.face);
    c[ImGuiCol_ScrollbarBg]           = toImVec4 (p.light);
    c[ImGuiCol_ScrollbarGrab]         = toImVec4 (grab);
    c[ImGuiCol_ScrollbarGrabHovered]  = toImVec4 (mix (grab, p.text, 0.2f));
    c[ImGuiCol_ScrollbarGrabActive]   = toImVec4 (mix (grab, p.text, 0.4f));
    c[ImGuiCol_CheckMark]             = toImVec4 (p.text);
    c[ImGuiCol_SliderGrab]            = toImVec4 (grab);
    c[ImGuiCol_SliderGrabActive]      = toImVec4 (p.selection);
    c[ImGuiCol_Button]                = toImVec4 (button);
    c[ImGuiCol_ButtonHovered]         = toImVec4 (buttonHover);
    c[ImGuiCol_ButtonActive]          = toImVec4 (buttonActive);
    c[ImGuiCol_Header]                = toImVec4 (p.selection, 0.6f);
    c[ImGuiCol_HeaderHovered]         = toImVec4 (p.selection, 0.8f);
    c[ImGuiCol_HeaderActive]          = toImVec4 (p.selection);
    c[ImGuiCol_Separator]             = toImVec4 (p.shadow);
    c[ImGuiCol_SeparatorHovered]      = toImVec4 (p.selection, 0.8f);
    c[ImGuiCol_SeparatorActive]       = toImVec4 (p.selection);
    c[ImGuiCol_ResizeGrip]            = toImVec4 (p.shadow, 0.5f);
    c[ImGuiCol_ResizeGripHovered]     = toImVec4 (p.selection, 0.7f);
    c[ImGuiCol_ResizeGripActive]      = toImVec4 (p.selection);
   #if IMGUI_VERSION_NUM >= 19090
    c[ImGuiCol_Tab]                   = toImVec4 (p.light);
    c[ImGuiCol_TabHovered]            = toImVec4 (p.selection, 0.8f);
    c[ImGuiCol_TabSelected]           = toImVec4 (p.face);
    c[ImGuiCol_TabDimmed]             = toImVec4 (p.light);
    c[ImGuiCol_TabDimmedSelected]     = toImVec4 (p.face);
   #else
    c[ImGuiCol_Tab]                   = toImVec4 (p.light);
    c[ImGuiCol_TabHovered]            = toImVec4 (p.selection, 0.8f);
    c[ImGuiCol_TabActive]             = toImVec4 (p.face);
    c[ImGuiCol_TabUnfocused]          = toImVec4 (p.light);
    c[ImGuiCol_TabUnfocusedActive]    = toImVec4 (p.face);
   #endif
    c[ImGuiCol_PlotLines]             = toImVec4 (p.wave);
    c[ImGuiCol_PlotLinesHovered]      = toImVec4 (p.selection);
    c[ImGuiCol_PlotHistogram]         = toImVec4 (p.wave);
    c[ImGuiCol_PlotHistogramHovered]  = toImVec4 (p.selection);
    c[ImGuiCol_TableHeaderBg]         = toImVec4 (p.face);
    c[ImGuiCol_TableBorderStrong]     = toImVec4 (p.shadow);
    c[ImGuiCol_TableBorderLight]      = toImVec4 (mix (p.shadow, p.face, 0.5f));
    c[ImGuiCol_TableRowBg]            = toImVec4 (p.window, 0.0f);
    c[ImGuiCol_TableRowBgAlt]         = toImVec4 (mix (p.window, p.face, 0.2f));
    c[ImGuiCol_TextSelectedBg]        = toImVec4 (p.selection, 0.5f);
    c[ImGuiCol_DragDropTarget]        = toImVec4 (p.selection);
    c[ImGuiCol_NavHighlight]          = toImVec4 (p.selection);
    c[ImGuiCol_NavWindowingHighlight] = toImVec4 (p.text, 0.7f);
    c[ImGuiCol_NavWindowingDimBg]     = toImVec4 (p.shadow, 0.2f);
    c[ImGuiCol_ModalWindowDimBg]      = toImVec4 (p.shadow, 0.35f);

    const float round = flat ? 0.0f : 3.0f;
    style.FrameRounding = style.GrabRounding = style.TabRounding = style.PopupRounding = round;
    style.WindowRounding = style.ChildRounding = style.ScrollbarRounding = flat ? 0.0f : 2.0f;
    style.WindowBorderSize = style.FrameBorderSize = style.PopupBorderSize = 1.0f;
}

inline ThemeChoice& currentChoice() { static ThemeChoice c; return c; } // the choice last passed to apply()

// Paints a selection highlight from selectionLook(): flat when the style has no gradient, otherwise a gradient with an
// outline; gel adds a light line along the top and glass a gloss over the upper half and a rim just inside the edge.
// active = false is a list without focus.
inline void paintSelection (ImDrawList* list, ImVec2 min, ImVec2 max, const Palette& p, bool active = true)
{
    const auto look = selectionLook (p, active);
    if (! look.hasGradient && ! look.hasOutline && look.glossAlpha <= 0.0f && look.rimAlpha <= 0.0f)
    {
        list->AddRectFilled (min, max, toImU32 (look.top));
        return;
    }
    const ImVec2 a (min.x + 0.5f, min.y + 0.5f), b (max.x - 0.5f, max.y - 0.5f);
    const float corner = std::min (look.radius, (b.y - a.y) * 0.5f);
    // Rounded corners with a gradient: fill the rounded shape with the middle colour, then lay the gradient over the
    // straight part, leaving the corner radius uncovered at the left and right.
    list->AddRectFilled (a, b, toImU32 (mix (look.top, look.bottom, 0.5f)), corner);
    const ImVec2 inner0 (a.x + corner, a.y), inner1 (b.x - corner, b.y);
    list->AddRectFilledMultiColor (inner0, inner1, toImU32 (look.top), toImU32 (look.top), toImU32 (look.bottom), toImU32 (look.bottom));
    if (look.glossAlpha > 0.0f)
        list->AddRectFilled (a, ImVec2 (b.x, a.y + (b.y - a.y) * 0.5f), IM_COL32 (255, 255, 255, (int) std::lround (look.glossAlpha * 255)), corner);
    if (look.rimAlpha > 0.0f)
    {
        const ImU32 white = IM_COL32 (255, 255, 255, (int) std::lround (look.rimAlpha * 255));
        if (p.style == Style::Glass) list->AddRect (ImVec2 (a.x + 1, a.y + 1), ImVec2 (b.x - 1, b.y - 1), white, std::max (0.0f, corner - 1), 0, 1.0f);
        else list->AddLine (ImVec2 (a.x + corner, a.y + 1.5f), ImVec2 (b.x - corner, a.y + 1.5f), white);
    }
    if (look.hasOutline) list->AddRect (a, b, toImU32 (look.outline), corner, 0, 1.0f);
}

// The background of a list, text field or similar: the window colour with a shadow just inside the top edge in gel and
// glass, stronger on dark palettes.
inline void paintFieldBackground (ImDrawList* list, ImVec2 min, ImVec2 max, const Palette& p)
{
    list->AddRectFilled (min, max, toImU32 (p.window));
    const float shade = fieldShade (p);
    if (shade <= 0.0f) return;
    const ImU32 top = IM_COL32 (0, 0, 0, (int) std::lround (shade * 255));
    list->AddRectFilledMultiColor (min, ImVec2 (max.x, std::min (max.y, min.y + 6.0f)), top, top, IM_COL32 (0, 0, 0, 0), IM_COL32 (0, 0, 0, 0));
}

// ImGui::Selectable drawn with the theme's selection look instead of the flat header colour. Takes the same arguments.
// A list without window focus shows the muted selection.
inline bool Selectable (const char* label, bool selected, ImGuiSelectableFlags flags = 0, ImVec2 size = ImVec2 (0, 0))
{
    const auto palette = makePalette (currentChoice());
    ImDrawList* list = ImGui::GetWindowDrawList();
    list->ChannelsSplit (2);
    list->ChannelsSetCurrent (1);
    ImGui::PushStyleColor (ImGuiCol_Header, ImVec4 (0, 0, 0, 0));
    ImGui::PushStyleColor (ImGuiCol_HeaderActive, ImVec4 (0, 0, 0, 0));
    const bool clicked = ImGui::Selectable (label, selected, flags, size);
    ImGui::PopStyleColor (2);
    list->ChannelsSetCurrent (0);
    if (selected)
        paintSelection (list, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), palette, ImGui::IsWindowFocused (ImGuiFocusedFlags_RootAndChildWindows));
    list->ChannelsMerge();
    return clicked;
}

// Applies the choice to the current ImGui context.
inline void apply (const ThemeChoice& choice) { currentChoice() = choice; applyPalette (ImGui::GetStyle(), makePalette (choice)); }

// Draws "Dark Mode" and the "Theme" and "Color" submenus inside an open menu or menu bar.
// Returns true when the choice changed; it is applied already. Save it as you like.
inline bool themeMenuItems (ThemeChoice& choice)
{
    bool changed = false;
    if (ImGui::MenuItem ("Dark Mode", nullptr, choice.darkMode)) { choice.darkMode = ! choice.darkMode; changed = true; }
    if (ImGui::BeginMenu ("Theme"))
    {
        for (auto& t : themes())
            if (ImGui::MenuItem (t.name.c_str(), nullptr, choice.theme == t.id) && choice.theme != t.id) { choice.theme = t.id; changed = true; }
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu ("Color"))
    {
        for (auto& c : colourChoices())
            if (ImGui::MenuItem (c.name.c_str(), nullptr, choice.colour == c.id) && choice.colour != c.id) { choice.colour = c.id; changed = true; }
        ImGui::EndMenu();
    }
    if (changed) apply (choice);
    return changed;
}
} // namespace classic
