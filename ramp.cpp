#include "ramp.h"

Ramp::Ramp(string tex,int row,int column,Character* character):
    Tile(tex,row,column,character){}

pair<bool, Tile*> Ramp::onEnter(Character* who){
    return{true,this};
}
Tile* Ramp::onLeave(Tile* destTile, Character* who){
    return this;
}
