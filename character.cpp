#include "character.h"
#include "abstractController.h"
#include "dungeonCrawler.h"
#include <string>

using namespace std;

Character::Character(string texture, int strength, int stamina,bool isPlayer,Tile* tile, int moveDirection):
    texture(texture),tile(tile),strength(strength),stamina(stamina),moveDirection(moveDirection),isPlayer(isPlayer){

    hitpoints = getMaxHP();

    chars.push_back(QPixmap("textures/char/front/char_front_1"));
    chars.push_back(QPixmap("textures/char/back/char_back_1"));
    chars.push_back(QPixmap("textures/char/right/char_right_1"));
    chars.push_back(QPixmap("textures/char/left/char_left_1"));

    heros[1] = chars.at(3);
    heros[2] = chars.at(0);
    heros[3] = chars.at(2);
    heros[5] = chars.at(0);

    heros[7] = chars.at(3);
    heros[8] = chars.at(1);
    heros[9] = chars.at(2);

    heros[6] = chars.at(2);
    heros[4] = chars.at(3);
    game = nullptr;
}
Character::~Character(){}
string Character::getTexture() const{
    return texture;
}
Tile* Character::getTile() const{
    return tile;
}
void Character::setTile(Tile* t){
    tile = t;
}
AbstractController* Character::get_controller() const{
    return controller;
}
void Character::set_controller(AbstractController* c){
    controller = c;
}
int Character::move(){
    if(!controller) return 5;
    return controller->move();
}
int Character::get_moveDirection() const{
    return moveDirection;
}
void Character::set_moveDirection(int m){
    moveDirection = m;
}
QPixmap Character::get_chars(int dir) const{
    return heros[dir];
}
int Character::getMaxHP(){
    int maxHP;
    maxHP = 20 + stamina*5;
    return maxHP;
}

int Character::get_strength()const{
    return strength;
}
int Character::get_stamina()const{
    return stamina;
}
int Character::get_hitpoints() const{
    return hitpoints;
}
void Character::set_game(DungeonCrawler* g){
    game = g;
}
DungeonCrawler* Character::get_game() const{
    return game;
}
void Character::set_stamina(int s){
    stamina = s;
}
void Character::set_strength(int s){
    strength = s;
}

bool Character::isDead(){
    return hitpoints <= 0;
}

void Character::get_damage(int dmg){
    hitpoints-= dmg;
}
bool Character::get_isPlayer() const{
    return isPlayer;
}
