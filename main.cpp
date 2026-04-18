#include <QApplication>
#include "graphicalUI.h"
#include "startscreen.h"
#include "dungeonCrawler.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    GraphicalUI* gui = new GraphicalUI();

    DungeonCrawler* game = new DungeonCrawler();
    gui->set_game(game);

    startScreen start(gui);
    start.show();

    return a.exec();
}
