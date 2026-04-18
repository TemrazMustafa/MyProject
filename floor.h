#ifndef FLOOR_H
#define FLOOR_H
#include "tile.h"
#include <string>

using namespace std;

class Floor:public Tile{
    int variant;
public:
    Floor(string tex,int row,int column,Character* character = nullptr);
    ~Floor();
    pair<bool, Tile*> onEnter(Character* who) override;
    Tile* onLeave(Tile* destTile, Character* who)override;
    int getVariant() const;
    void setVariant(int v);
};

#endif // FLOOR_H
