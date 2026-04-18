#ifndef DOOR_H
#define DOOR_H
#include "Passive.h"
#include "tile.h"

class Door : public Tile , public Passive{
    bool open;
public:
    Door(string tex,int row,int column, bool open ,Character* character = nullptr);
    bool get_open() const;
    void set_open(bool);
    pair<bool, Tile*> onEnter(Character* who) override;
    Tile* onLeave(Tile* destTile, Character* who) override;
    void notify() override;
};

#endif // DOOR_H
