#ifndef LEVELCHARGER_H
#define LEVELCHARGER_H
#include "tile.h"

class DungeonCrawler;
class Level;

class LevelCharger : public Tile{
    Tile* tile_destination;
    Level* level_destinaiton;

public:
    LevelCharger(string tex,int row,int column,Level* level_destination = nullptr,Tile* tile_destination = nullptr,Character* character = nullptr);
    ~LevelCharger();

    Tile* getTile_destination() const;
    void setTile_destination(Tile* d);

    Level* getLevel_destination() const;
    void setLevel_destinatoin(Level* lvl);

    Tile* onLeave(Tile* destTile, Character* who) override;
    pair<bool, Tile*> onEnter(Character* who) override;
};

#endif // LEVELCHARGER_H
