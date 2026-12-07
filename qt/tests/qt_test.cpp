#include "classic_look/classic_qt.h"
#include <QMenu>
#include <QTemporaryDir>
#include <cstdio>

static int failures = 0;
#define CHECK(x) do { if (! (x)) { std::printf ("FAIL line %d: %s\n", __LINE__, #x); ++failures; } } while (false)

int main (int argc, char** argv)
{
    QApplication app (argc, argv);
    using namespace classic;

    const auto p = makePalette ("glass", true, "green");
    const auto q = toQPalette (p);
    CHECK (q.color (QPalette::Highlight) == QColor (0x3a, 0x7d, 0x32));
    CHECK (q.color (QPalette::Window) == toQColor (p.face));
    CHECK (q.color (QPalette::Disabled, QPalette::Text) != q.color (QPalette::Active, QPalette::Text));

    ThemeChoice choice { "gel", true, "red" };
    apply (choice);
    CHECK (QApplication::palette().color (QPalette::Highlight) == toQColor (makePalette (choice).selection));
    CHECK (QApplication::style()->objectName().toLower() == "fusion");

    QTemporaryDir dir;
    const auto path = dir.filePath ("settings.ini");
    {
        QSettings s (path, QSettings::IniFormat);
        save (choice, s);
    }
    ThemeChoice loaded;
    QSettings s (path, QSettings::IniFormat);
    load (loaded, s);
    CHECK (loaded == choice);
    ThemeChoice empty;
    QTemporaryDir other;
    QSettings none (other.filePath ("none.ini"), QSettings::IniFormat);
    load (empty, none);
    CHECK (empty == ThemeChoice());

    QMenu menu;
    int changes = 0;
    ThemeChoice menuChoice;
    addMenus (&menu, menuChoice, [&changes] { ++changes; });
    CHECK (menu.actions().size() == 3);
    menu.actions()[0]->trigger();
    CHECK (menuChoice.darkMode && changes == 1);
    auto* themeMenu = menu.actions()[1]->menu();
    CHECK (themeMenu != nullptr && themeMenu->actions().size() == (int) themes().size());
    themeMenu->actions()[2]->trigger();
    CHECK (menuChoice.theme == "glass" && changes == 2);
    auto* colourMenu = menu.actions()[2]->menu();
    CHECK (colourMenu != nullptr && colourMenu->actions().size() == (int) colourChoices().size());
    colourMenu->actions()[3]->trigger();
    CHECK (menuChoice.colour == "purple" && changes == 3);
    CHECK (QApplication::palette().color (QPalette::Highlight) == QColor (0x6b, 0x3f, 0xa0));

    std::printf (failures == 0 ? "Qt tests passed\n" : "Qt tests failed\n");
    return failures == 0 ? 0 : 1;
}
