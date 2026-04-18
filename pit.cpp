#include "pit.h"
#include "ramp.h"
class Ramp;

Pit::Pit(string tex,int row,int column,Character* character):
    Tile(tex,row,column,character){}

pair<bool, Tile*> Pit::onEnter(Character* who)
{
    return {true,this};
}

Tile* Pit::onLeave(Tile* destTile, Character* who){
    Pit* pit = dynamic_cast<Pit*>( destTile);
    Ramp* ramp = dynamic_cast<Ramp*> (destTile);
    if(pit != nullptr || ramp != nullptr){
        return this;
    }
    return nullptr;
}
