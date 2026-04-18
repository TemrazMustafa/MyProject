#include "switch.h"

using namespace std;

Switch::Switch(string tex,int row,int column,Character* character)
    : Tile(tex,row,column,character){}
pair<bool, Tile*> Switch::onEnter(Character* who){
    if(!who->get_isPlayer()) return {true,this};

    activate();
    return{true,this};
}
Tile* Switch::onLeave(Tile* destTile, Character* who){
    return this;
}
