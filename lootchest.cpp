#include "lootchest.h"
#include "graphicalUI.h"
#include "startscreen.h"
#include <QMessageBox>

class startScreen;
using namespace std;

LootChest::LootChest(string tex,int row,int column,Character* character) :
    Tile(tex,row,column,character){}
LootChest::~LootChest(){}
pair<bool, Tile*> LootChest::onEnter(Character* who)
{
    if (!who || !who->get_isPlayer())
        return {false, nullptr};

    DungeonCrawler* game = who->get_game();
    if (!game)
        return {false, nullptr};

    QMessageBox::information(
        nullptr,
        "Victory ",
        "You found the treasure!\nYou won the game!"
        );
    startScreen* s = new startScreen();
    game->getGraphicalUI()->hide();
    s->show();
    return{true,this};
}
Tile* LootChest::onLeave(Tile* destTile, Character* who){
    return this;
}
