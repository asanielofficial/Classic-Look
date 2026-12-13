#include "classic_look/classic_qt.h"
#include <QImage>
#include <QMenu>
#include <QPainter>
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

    {
        // paintSelection: flat in bevel; gradient with an outline in gel; muted when inactive
        QImage image (40, 20, QImage::Format_ARGB32);
        auto pixel = [&] (const char* theme, bool active, int y) {
            const auto pal = makePalette (theme, false, "default");
            image.fill (Qt::white);
            QPainter painter (&image);
            paintSelection (painter, QRectF (0, 0, 40, 20), pal, active);
            painter.end();
            return image.pixelColor (20, y);
        };
        CHECK (pixel ("bevel", true, 3) == pixel ("bevel", true, 16));
        CHECK (pixel ("bevel", true, 10) == toQColor (makePalette ("bevel", false, "default").selection));
        CHECK (pixel ("gel", true, 4) != pixel ("gel", true, 16));
        CHECK (pixel ("gel", false, 10) != pixel ("gel", true, 10));
        QImage field (40, 20, QImage::Format_ARGB32);
        field.fill (Qt::black);
        const auto gelPal = makePalette ("gel", false, "default");
        QPainter fp (&field);
        paintFieldBackground (fp, QRectF (0, 0, 40, 20), gelPal);
        fp.end();
        CHECK (field.pixelColor (20, 0) != field.pixelColor (20, 15));
        CHECK (field.pixelColor (20, 15) == toQColor (gelPal.window));
    }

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
