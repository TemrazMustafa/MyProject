#include "LevelCharger.h"
#include "character.h"
#include "dungeonCrawler.h"
#include "level.h"

LevelCharger::LevelCharger(string tex,int row,int column,Level* level_destination,Tile* tile_destination,Character* character):
    Tile(tex,row,column,character),level_destinaiton(level_destination),tile_destination(tile_destination){}

LevelCharger::~LevelCharger(){}
Tile* LevelCharger::getTile_destination() const{
    return tile_destination;
}

void LevelCharger::setTile_destination(Tile* d){
    tile_destination = d;
}

Level* LevelCharger::getLevel_destination() const{
    return level_destinaiton;
}

void LevelCharger::setLevel_destinatoin(Level* lvl){
    level_destinaiton = lvl;
}

Tile* LevelCharger::onLeave(Tile* destTile, Character* who){
    return this;
}

pair<bool, Tile*> LevelCharger::onEnter(Character* who)
{
    if (!who || !who->get_isPlayer())
        return {false, nullptr};

    if (!level_destinaiton || !tile_destination)
        return {false, nullptr};

    DungeonCrawler* game = who->get_game();
    if (!game)
        return {false, nullptr};

    Tile* oldTile = who->getTile();
    if (oldTile)
        oldTile->setCharacter(nullptr);

    int index = game->getLevelIndex(level_destinaiton);
    game->set_currentlevel(index);
    game->set_currentMap(level_destinaiton);

    level_destinaiton->placeCharacter(
        who,
        tile_destination->getRow(),
        tile_destination->getColumn()
        );

    return {true, level_destinaiton->getTile(
                      tile_destination->getRow(),
                      tile_destination->getColumn()
                      )};
}
