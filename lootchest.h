#ifndef LOOTCHEST_H
#define LOOTCHEST_H
#include "tile.h"

class LootChest : public Tile{
public:
    LootChest(string tex,int row,int column,Character* character = nullptr);
    ~LootChest();
    pair<bool, Tile*> onEnter(Character* who) override;
    Tile* onLeave(Tile* destTile, Character* who)override;
};

#endif // LOOTCHEST_H
