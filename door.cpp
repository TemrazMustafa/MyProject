#include "door.h"

Door::Door(string tex,int row,int column, bool open ,Character* character):
    Tile(tex,row,column,character),open(false){}
bool Door::get_open() const{
    return open;
}
void Door::set_open(bool isOpen){
    open = isOpen;
}
pair<bool, Tile*> Door::onEnter(Character* who)
{
    if(open){
        return {true,this};
    }
    return {false,nullptr};
}
Tile* Door::onLeave(Tile* destTile, Character* who) {
    return this;
}

void Door::notify(){
    open = !open;
    if(open){
        this->set_texture("/");
    }
    else {
        this->set_texture("X");
    }
}
