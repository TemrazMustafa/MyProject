#include "wall.h"
#include <string>

using namespace std;

Wall::Wall(string tex,int row,int column,Character* character):
    Tile(tex,row,column,character){}
Wall::~Wall(){}
pair<bool, Tile*> Wall::onEnter(Character* who){
    return{false,nullptr};
}
Tile* Wall::onLeave(Tile* destTile, Character* who){
    return this;
}
