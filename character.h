#ifndef CHARACTER_H
#define CHARACTER_H
#include <string>
#include <QMap>
#include <QPixmap>
#include <vector>


using namespace std;

class AbstractController;
class Tile;
class DungeonCrawler;
class Character{
private:
    string texture;
    Tile* tile;
    bool isPlayer;
    AbstractController* controller;
    int moveDirection;
    QMap<int,QPixmap> heros;
    vector<QPixmap>chars;
    int strength;
    int stamina;
    int hitpoints;
    DungeonCrawler* game = nullptr;
public:
    Character(string texture,int strengh,int stamina, bool isPlayer,Tile* tile = nullptr,int moveDirection = 5);
    ~Character();
    string getTexture() const;
    Tile* getTile() const;
    void setTile(Tile*);
    int move();
    AbstractController* get_controller() const;
    void set_controller(AbstractController* c);
    int get_moveDirection() const;
    void set_moveDirection(int m);
    QPixmap get_chars(int dir) const;
    int getMaxHP();
    int get_strength()const;
    int get_stamina()const;
    int get_hitpoints() const;
    void set_game(DungeonCrawler* g);
    DungeonCrawler* get_game() const;
    void set_stamina(int s);
    void set_strength(int s);
    void get_damage(int dma);
    bool isDead();
    bool get_isPlayer() const;
};

#endif // CHARACTER_H
