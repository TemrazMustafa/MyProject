#ifndef PIT_H
#define PIT_H
#include "tile.h"

class Pit : public Tile{
public:
    Pit(string tex,int row,int column,Character* character = nullptr);
    pair<bool, Tile*> onEnter(Character* who) override;
    Tile* onLeave(Tile* destTile, Character* who) override;
};

#endif // PIT_H
