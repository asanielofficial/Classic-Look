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
    const auto buttonHover = p.style == Style::Aero ? orElse (p.hoverTop, p.buttonTop) : flat ? mix (p.face, p.light, 0.5f) : p.buttonTop;
    const auto buttonActive = mix (button, p.shadow, 0.3f);
    const auto outline = flat ? p.dark : p.style == Style::Luna ? orElse (p.buttonOutline, p.shadow) : p.shadow;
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

// Applies the choice to the current ImGui context.
inline void apply (const ThemeChoice& choice) { applyPalette (ImGui::GetStyle(), makePalette (choice)); }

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
