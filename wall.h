#ifndef WALL_H
#define WALL_H
#include "tile.h"
#include <string>

using namespace std;

class Wall:public Tile{
public:
    Wall(string tex,int row,int column,Character* character = nullptr);
    ~Wall();
    pair<bool, Tile*> onEnter(Character* who) override;
    Tile* onLeave(Tile* destTile, Character* who) override;
};

#endif // WALL_H
