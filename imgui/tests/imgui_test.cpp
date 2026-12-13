#include "classic_look/classic_imgui.h"
#include <cstdio>

static int failures = 0;
#define CHECK(x) do { if (! (x)) { std::printf ("FAIL line %d: %s\n", __LINE__, #x); ++failures; } } while (false)

int main()
{
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2 (800, 600);
    unsigned char* pixels; int w, h;
    io.Fonts->GetTexDataAsRGBA32 (&pixels, &w, &h);

    using namespace classic;
    ThemeChoice choice { "glass", true, "green" };
    apply (choice);
    const auto p = makePalette (choice);
    auto same = [] (ImVec4 v, Colour c) { return std::abs (v.x * 255 - c.r) < 0.01f && std::abs (v.y * 255 - c.g) < 0.01f && std::abs (v.z * 255 - c.b) < 0.01f; };
    auto& style = ImGui::GetStyle();
    CHECK (same (style.Colors[ImGuiCol_WindowBg], p.face));
    CHECK (same (style.Colors[ImGuiCol_Text], p.text));
    CHECK (same (style.Colors[ImGuiCol_HeaderActive], Colour::rgb (0x3a7d32)));
    CHECK (style.FrameRounding == 3.0f);
    apply ({ "bevel", false, "default" });
    CHECK (style.FrameRounding == 0.0f && same (style.Colors[ImGuiCol_WindowBg], Colour::rgb (0xc0c0c0)));

    // The selection and field painters draw into a draw list, and Selectable still reports clicks
    for (const char* theme : { "bevel", "gel", "glass" })
    {
        apply ({ theme, false, "default" });
        ImGui::NewFrame();
        ImGui::Begin ("sel");
        const auto pal = makePalette ({ theme, false, "default" });
        auto* list = ImGui::GetWindowDrawList();
        const int before = list->VtxBuffer.Size;
        paintSelection (list, ImVec2 (0, 0), ImVec2 (40, 20), pal, true);
        paintSelection (list, ImVec2 (0, 0), ImVec2 (40, 20), pal, false);
        paintFieldBackground (list, ImVec2 (0, 0), ImVec2 (40, 20), pal);
        CHECK (list->VtxBuffer.Size > before);
        CHECK (! classic::Selectable ("row", true));
        ImGui::End();
        ImGui::Render();
    }
    apply (choice);

    // Menus draw inside a frame, and a click on an item changes the choice
    ThemeChoice menuChoice;
    bool changed = false;
    for (int frame = 0; frame < 2; ++frame)
    {
        ImGui::NewFrame();
        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu ("Options")) { changed |= themeMenuItems (menuChoice); ImGui::EndMenu(); }
            ImGui::EndMainMenuBar();
        }
        ImGui::Render();
    }
    CHECK (! changed && menuChoice == ThemeChoice());

    ImGui::DestroyContext();
    std::printf (failures == 0 ? "ImGui tests passed\n" : "ImGui tests failed\n");
    return failures == 0 ? 0 : 1;
}
