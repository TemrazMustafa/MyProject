#ifndef PORTAL_H
#define PORTAL_H
#include "tile.h"

using namespace std;

class Portal:public Tile{
    Tile* destination;
    int variant;
public:
    Portal(int row,int column,Tile* destination = nullptr,Character* character = nullptr);
    ~Portal();
    Tile* getDestination() const;
    void setDestination(Tile* d);
    pair<bool, Tile*> onEnter(Character* who) override;
    Tile* onLeave(Tile* destTile, Character* who) override;
    int get_variant() const;
    void set_variant(int v);
};

#endif // PORTAL_H
