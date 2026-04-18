#include "portal.h"
#include "character.h"
#include <string>

using namespace std;

Portal::Portal(int row,int column,Tile* destination,Character* character):
    Tile("O",row,column,character),destination(destination){
    variant = rand()%3;
}
Portal::~Portal(){}
Tile* Portal::getDestination() const{
    return destination;
}
pair<bool, Tile*> Portal::onEnter(Character* who){
    if(!who) return {true,nullptr};

    if(destination == nullptr)return {true,nullptr};

    if(!who->get_isPlayer()) return {true,this};
    return {true,destination};
}
Tile* Portal::onLeave(Tile* destTile, Character* who){
    return this;
}
void Portal::setDestination(Tile* d){
    destination = d;
}
int Portal::get_variant() const{
    return variant;
}
void Portal::set_variant(int v){
    variant = v;
}
