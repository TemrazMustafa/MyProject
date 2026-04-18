#ifndef SWITCH_H
#define SWITCH_H
#include "tile.h"
#include "Active.h"

class Switch : public Tile , public Active{
public:
    Switch(string tex,int row,int column,Character* character = nullptr);
    pair<bool, Tile*> onEnter(Character* who) override;
    Tile* onLeave(Tile* destTile, Character* who) override;
};

#endif // SWITCH_H
