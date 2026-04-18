#ifndef RAMP_H
#define RAMP_H
#include "tile.h"

class Ramp : public Tile{
public:
    Ramp(string tex,int row,int column,Character* character = nullptr);
    pair<bool, Tile*> onEnter(Character* who) override;
    Tile* onLeave(Tile* destTile, Character* who) override;
};

#endif // RAMP_H
