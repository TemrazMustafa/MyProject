#include "floor.h"

using namespace std;

Floor::Floor(string tex,int row,int column,Character* character) :
    Tile(tex,row,column,character){
    variant = rand() % 4;
}
Floor::~Floor(){}
pair<bool, Tile*> Floor::onEnter(Character* who)
{
    return {true,this};
}
Tile* Floor::onLeave(Tile* destTile, Character* who){
    return this;
}
int Floor::getVariant() const {
    return variant;
}

void Floor::setVariant(int v) {
    variant = v;
}
