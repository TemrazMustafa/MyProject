#ifndef TILE_H
#define TILE_H
#include "character.h"
#include "dungeonCrawler.h"
#include <string>

using namespace std;

class Character;
class Tile{
private:
    string texture;
    Character* character;
    const int row;
    const int column;
public:
    Tile(string tex,int row,int column,Character* character = nullptr);
    virtual ~Tile();
    string getTexture() const;
    Character* getCharacter() const;
    const int getRow() const;
    const int getColumn() const;
    void setCharacter(Character&);
    bool hasCharacter() const;
    virtual pair<bool, Tile*> onEnter(Character* who) = 0;
    virtual Tile* onLeave(Tile* destTile, Character* who) = 0;
    bool moveTo(Tile* destTile, Character* who);
    void setCharacter(Character*);
    void set_texture(string);
protected:
    bool handleCombat(Character* attacker);
};

#endif // TILE_H
