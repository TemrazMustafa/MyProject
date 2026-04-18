#include "dungeonCrawler.h"
#include "GuardController.h"
#include "character.h"
#include "door.h"
#include "floor.h"
#include "graphicalUI.h"
#include "json.hpp"
#include "level.h"
#include "switch.h"
#include "wall.h"
#include "pit.h"
#include "ramp.h"
#include "float.h"
#include "portal.h"
#include "LevelCharger.h"
#include "tile.h"
#include "startscreen.h"
#include "QMessageBox"
#include "lootchest.h"
#include "attackController.h"
#include <fstream>

using namespace std;
using json = nlohmann::json;

DungeonCrawler::DungeonCrawler()
{
    ui = new GraphicalUI();
    ui->set_game(this);



        startNewGame();

}


DungeonCrawler::~DungeonCrawler() {
    delete ui;

    for(Level* lvl : levels){
        delete lvl;
    }
}

void DungeonCrawler::turn(int movingDir)
{
    if (!hero) return;

    Tile* currentTile = hero->getTile();
    if (!currentTile) return;

    int r = currentTile->getRow();
    int c = currentTile->getColumn();
    int nr = r, nc = c;

    switch (movingDir) {
    case 1: nr++; nc--; break;
    case 2: nr++; break;
    case 3: nr++; nc++; break;
    case 4: nc--; break;
    case 5: break;
    case 6: nc++; break;
    case 7: nr--; nc--; break;
    case 8: nr--; break;
    case 9: nr--; nc++; break;
    default: return;
    }

    Tile* dest = currentMap->getTile(nr, nc);
    if (dest) {
        hero->set_moveDirection(movingDir);
        currentTile->moveTo(dest, hero);
    }

    for (Character* npc : currentMap->get_characters()) {
        if (!npc || npc == hero) continue;

        AbstractController* ctrl = npc->get_controller();
        if(!ctrl) continue;

        int dir = ctrl->move();
        Tile* t = npc->getTile();
        if (!t) continue;

        int rr = t->getRow();
        int cc = t->getColumn();
        int nnr = rr, nnc = cc;

        switch (dir) {
        case 1: nnr++; nnc--; break;
        case 2: nnr++; break;
        case 3: nnr++; nnc++; break;
        case 4: nnc--; break;
        case 5: break;
        case 6: nnc++; break;
        case 7: nnr--; nnc--; break;
        case 8: nnr--; break;
        case 9: nnr--; nnc++; break;
        default: continue;
        }

        Tile* npcDest = currentMap->getTile(nnr, nnc);
        if (npcDest) {
            t->moveTo(npcDest, npc);
        }
    }

    ui->update_status(
        hero->get_hitpoints(),
        hero->get_strength(),
        hero->get_stamina()
        );

    currentMap->cleanDeadCharacters();
    ui->draw(currentMap);
}

GraphicalUI* DungeonCrawler::getUI() const {
    return ui;
}

const std::vector<Level*>& DungeonCrawler::getLevels() const{
    return levels;
}

Character* DungeonCrawler::getCharacter() const {
    return hero;
}
GraphicalUI* DungeonCrawler::getGraphicalUI() const {
    return dynamic_cast<GraphicalUI*>(ui);
}
void DungeonCrawler::add_level(Level* level){
    for(Level* lvl : levels){
        if(lvl == level) return;
    }
    levels.push_back(level);
}
int DungeonCrawler::get_currentlevel() const{
    return currentlevel;
}

void DungeonCrawler::set_currentlevel(int c){
    currentlevel = c;
}

void DungeonCrawler::set_currentMap(Level* l)
{
    if(!l) return;

    currentMap = l;

    if(ui){
        ui->draw(currentMap);
    }
}



void DungeonCrawler::remove_hero(){
    if(!hero) return;
    QMessageBox::information(
        nullptr,
        "Game Over",
        "You lost!"
        );
    startScreen* s = new startScreen();
    getGraphicalUI()->hide();
    s->show();
    hero = nullptr;
}
Level* DungeonCrawler::get_current_Map() const{
    return levels.at(currentlevel);
}

void DungeonCrawler::spawnZombies()
{
    Character* z1 = new Character("G",8,5,false);
    z1->set_game(this);
    z1->set_controller(new GuardController("14987623"));
    levels[0]->placeCharacter(z1,6,6);

    Character* z2 = new Character("G",8,5,false);
    z2->set_game(this);
    z2->set_controller(new GuardController("14987623"));
    levels[0]->placeCharacter(z2,2,2);

    Character* z3 = new Character("G",8,5,false);
    z3->set_game(this);
    z3->set_controller(new AttackController(z3,levels[1],hero));
    levels[1]->placeCharacter(z3,3,3);
}
void DungeonCrawler::saveGame(const std::string& filename){
    json j;
    j["currentlevel"] = currentlevel;
    j["levels"] = json::array();

    for(auto& lvl : levels){
        json jsonlvl;
        lvl->saveToJson(jsonlvl);
        j["levels"].push_back(jsonlvl);
    }

    ofstream out(filename);
    if(!out.is_open()){
        return;
    }

    out << j.dump(4);
    out.close();
}

void DungeonCrawler::loadGame(const std::string& filename)
{
    json j;
    ifstream in(filename);
    if(!in.is_open()){
        return;
    }

    in >> j;
    in.close();

    for(Level* lvl : levels){
        delete lvl;
    }
    levels.clear();

    hero = nullptr;

    currentlevel = j["currentlevel"];
    qDebug() << "Loaded currentlevel =" << currentlevel;

    for(auto& lvljson : j["levels"]){
        Level* lvl = new Level();
        lvl->set_game(this);
        levels.push_back(lvl);
    }

    for(size_t i = 0; i < levels.size(); ++i){
        levels[i]->loadFromJson(j["levels"][i]);
    }

    if(levels.empty()){
        return;
    }

    if(currentlevel < 0 || currentlevel >= (int)levels.size()){
        currentlevel = 0;
    }

    currentMap = levels[currentlevel];

    for(Level* lvl : levels){
        for(Character* c : lvl->get_characters()){
            if(c && c->get_isPlayer()){
                hero = c;
                break;
            }
        }
        if(hero) break;
    }

    if(!hero){
        return;
    }

    for(size_t i = 0; i < levels.size(); ++i){
        Level* lvl = levels[i];
        auto& lvljson = j["levels"][i];

        for(Character* c : lvl->get_characters()){
            if(!c || c->get_isPlayer()) continue;

            for(auto& chj : lvljson["characters"]){
                if(chj["row"] == c->getTile()->getRow() &&
                    chj["col"] == c->getTile()->getColumn()){

                    std::string type = chj["controller"];

                    if(type == "guard"){
                        std::string pattern = chj.value("pattern", "");
                        c->set_controller(new GuardController(pattern));
                    }
                    else{
                        c->set_controller(new AttackController(c, lvl, hero));
                    }
                    break;
                }
            }
        }
    }

    if(ui){
        set_currentMap(currentMap);
        ui->draw(currentMap);
        ui->update_status(
            hero->get_hitpoints(),
            hero->get_strength(),
            hero->get_stamina()
            );
    }
}

void DungeonCrawler::startNewGame()
{
    currentlevel = 0;

    Level* lvl = new Level();
    lvl->set_game(this);
    add_level(lvl);

    Level* lvl_2 = new Level();
    lvl_2->set_game(this);
    add_level(lvl_2);

    vector<string> layout = {
        "################",
        "#.......#O._<..#",
        "#O....###.___..#",
        "#.....#O#......#",
        "#.......###X####",
        "#########......#",
        "#O....?##.....L#",
        "############C###"
    };

    int height = 8;
    int width  = 16;

    lvl_2->set_height(height);
    lvl_2->setwidth(width);

    lvl_2->get_tiles().resize(height);
    for(size_t i = 0 ; i < (size_t)height ; i++){
        lvl_2->get_tiles().at(i).resize(width,nullptr);
        for(size_t j = 0 ; j<(size_t)width ; j++){
            char x = layout[i][j];
            switch (x) {
            case '#': lvl_2->set_tile(i,j,new Wall("#",i,j)); break;
            case 'O': lvl_2->set_tile(i,j,new Portal(i,j)); break;
            case '.': lvl_2->set_tile(i,j,new Floor(".",i,j)); break;
            case 'X': lvl_2->set_tile(i,j,new Door("X",i,j,false)); break;
            case '?': lvl_2->set_tile(i,j,new Switch("?",i,j)); break;
            case '_': lvl_2->set_tile(i,j,new Pit("_",i,j)); break;
            case '<': lvl_2->set_tile(i,j,new Ramp("<",i,j)); break;
            case 'L': lvl_2->set_tile(i,j,new LevelCharger("L",i,j)); break;
            case 'C': lvl_2->set_tile(i,j,new LootChest("C",i,j)); break;
            }
        }
    }

    Portal* p1 = dynamic_cast<Portal*>(lvl_2->get_tiles()[2][1]);
    Portal* p2 = dynamic_cast<Portal*>(lvl_2->get_tiles()[6][1]);
    Portal* p3 = dynamic_cast<Portal*>(lvl_2->get_tiles()[1][9]);
    Portal* p4 = dynamic_cast<Portal*>(lvl_2->get_tiles()[3][7]);

    if(p1 && p2 && p3 && p4){
        p1->setDestination(p2);
        p2->setDestination(p1);
        p3->setDestination(p4);
        p4->setDestination(p3);
    }

    Switch* s1 = dynamic_cast<Switch*>(lvl_2->get_tiles()[6][6]);
    Door* d1   = dynamic_cast<Door*>(lvl_2->get_tiles()[4][11]);
    if(s1 && d1){
        s1->attach(d1);
    }

    LevelCharger* l1 = dynamic_cast<LevelCharger*>(lvl_2->get_tiles()[6][14]);
    LevelCharger* l2 = dynamic_cast<LevelCharger*>(lvl->get_tiles()[7][7]);

    if(l1 && l2){
        l1->setLevel_destinatoin(lvl);
        l2->setLevel_destinatoin(lvl_2);

        l1->setTile_destination(lvl->get_tiles()[1][1]);
        l2->setTile_destination(lvl_2->get_tiles()[1][1]);
    }

    int strength = 9;
    int stamina  = 20;

    hero = new Character("@",strength,stamina,true);
    hero->set_game(this);
    hero->set_moveDirection(5);

    ui->update_status(hero->get_hitpoints(),hero->get_strength(),hero->get_stamina());

    currentMap = levels.at(currentlevel);

    Tile* startTile = currentMap->getTile(1, 1);
    if (startTile != nullptr) {
        currentMap->placeCharacter(hero, 1, 1);
        hero->setTile(startTile);
    }

    spawnZombies();

    ui->draw(currentMap);
}
int DungeonCrawler::getLevelIndex(Level* lvl) const {
    for (int i = 0; i < levels.size(); i++) {
        if (levels[i] == lvl)
            return i;
    }
    return -1;
}
