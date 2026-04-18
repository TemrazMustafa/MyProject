#include "tile.h"
#include "character.h"
#include <string>

using namespace std;

Tile::Tile(string tex,int row,int column,Character* character):
    texture(tex),character(character),row(row),column(column){}
Tile::~Tile(){}
string Tile::getTexture() const{
    return texture;
}
Character* Tile::getCharacter() const{
    return character;
}
const int Tile::getRow() const{
    return row;
}
const int Tile::getColumn() const{
    return column;
}
bool Tile::hasCharacter() const{
    if(character == nullptr) return false;
    return true;
}
void Tile::setCharacter(Character* c){
    character = c;
}

bool Tile::moveTo(Tile* destTile, Character* who)
{
    if (!destTile || !who) return false;

    if (this->onLeave(destTile, who) == nullptr)
        return false;

    auto result = destTile->onEnter(who);
    if (!result.first || !result.second)
        return false;

    Tile* finalTile = result.second;


    if (finalTile->hasCharacter())
    {
        bool canMove = finalTile->handleCombat(who);

        if (!canMove)
            return false;
    }

    this->setCharacter(nullptr);
    finalTile->setCharacter(who);
    who->setTile(finalTile);

    return true;
}


void Tile::set_texture(string s){
    texture = s;
}
bool Tile::handleCombat(Character* attacker) {
    Character* defender = this->character;
    if(!defender) return true;

    if(defender->get_isPlayer() == attacker->get_isPlayer())
        return false;

    defender->get_damage(attacker->get_strength());
    attacker->get_damage(defender->get_strength());

    if(defender->isDead()) {
        this->setCharacter(nullptr);
        return true;
    }

    attacker->get_damage(defender->get_strength());

    if(attacker->isDead()) {
        return false;
    }

    return true;
}
