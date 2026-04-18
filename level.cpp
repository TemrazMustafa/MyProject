#include "level.h"
#include "GuardController.h"
#include "attackController.h"
#include "lootchest.h"
#include "tile.h"
#include <qdebug.h>
#include <vector>
#include "character.h"
#include "floor.h"
#include "wall.h"
#include "portal.h"
#include <typeinfo.h>
#include "ramp.h"
#include "pit.h"
#include "switch.h"
#include "door.h"
#include "LevelCharger.h"
#include <queue>
#include <vector>
#include <limits>
#include "json.hpp"

using json = nlohmann::json;

class GuardController;

using namespace std;

Level::Level(){
    vector<string> layout = {
        "########",
        "#O......#",
        "#.......#",
        "#._.<.._#",
        "#.____..#",
        "#######X#",
        "#O......#",
        "#...?..L#",
        "########"
    };

    height = layout.size();
    width = 0;
    for(const auto& row : layout){
        if(row.size()>width){
            width = row.size();
        }
    }
    tiles.resize(height);
    for(size_t i = 0 ; i < height ; i++){
        tiles[i].resize(width,nullptr);
        for(size_t j = 0 ; j<width ; j++){
            char x = layout[i][j];
            switch (x) {
            case '#':
                tiles[i][j] = new Wall("#",i,j);
                break;
            case 'O':
                tiles[i][j] = new Portal(i,j);
                break;
            case '.':
                tiles[i][j] = new Floor(".",i,j);
                break;
            case 'X':
                tiles[i][j] = new Door("X",i,j,false);
                break;
            case '?':
                tiles[i][j] = new Switch("?",i,j);
                break;
            case '_':
                tiles[i][j] = new Pit("_",i,j);
                break;
            case '<':
                tiles[i][j] = new Ramp("<",i,j);
                break;
            case 'L':
                tiles[i][j] = new LevelCharger("L",i,j);
                break;
        }
    }
    }
    Portal* p1 = dynamic_cast<Portal*>(tiles[1][1]);
    Portal* p2 = dynamic_cast<Portal*>(tiles[6][1]);

    if(p1 && p2){
        p1->setDestination(p2);
        p2->setDestination(p1);
    }
    Switch* s1 = dynamic_cast<Switch*>(tiles[7][4]);
    Door* d1 = dynamic_cast<Door*>(tiles[5][7]);
    if(s1&&d1){
        s1->attach(d1);
    }
}
    Level::~Level(){
    for(auto*  c : characters){
        delete c;
    }
    for(size_t i = 0; i < height ; i++){
        for(size_t w = 0 ; w < width ; w++){
            delete tiles[i][w];
        }
    }
}

Level::Level(const Level& other)
{
    height = other.height;
    width  = other.width;

    tiles.resize(height);
    for (int i = 0; i < height; ++i) {
        tiles[i].resize(width, nullptr);
        for (int j = 0; j < width; ++j) {
            Tile* src = other.tiles[i][j];
            if (!src) continue;

            if (auto w = dynamic_cast<Wall*>(src))
                tiles[i][j] = new Wall(*w);
            else if (auto f = dynamic_cast<Floor*>(src))
                tiles[i][j] = new Floor(*f);
            else if (auto d = dynamic_cast<Door*>(src))
                tiles[i][j] = new Door(*d);
            else if (auto s = dynamic_cast<Switch*>(src))
                tiles[i][j] = new Switch(*s);
            else if (auto p = dynamic_cast<Pit*>(src))
                tiles[i][j] = new Pit(*p);
            else if (auto r = dynamic_cast<Ramp*>(src))
                tiles[i][j] = new Ramp(*r);
            else if (auto po = dynamic_cast<Portal*>(src))
                tiles[i][j] = new Portal(*po);
            else if (auto lc = dynamic_cast<LevelCharger*>(src))
                tiles[i][j] = new LevelCharger(*lc);
            else if(auto lo = dynamic_cast<LootChest*>(src))
                tiles[i][j] = new LootChest(*lo);
        }

    }
}

Level& Level::operator=(const Level& other)
{
    if (this == &other)
        return *this;

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            delete tiles[i][j];
        }
    }

    tiles.clear();

    height = other.height;
    width  = other.width;

    tiles.resize(height);
    for (int i = 0; i < height; ++i) {
        tiles[i].resize(width, nullptr);
        for (int j = 0; j < width; ++j) {
            Tile* src = other.tiles[i][j];
            if (!src) continue;

            if (auto w = dynamic_cast<Wall*>(src))
                tiles[i][j] = new Wall(*w);
            else if (auto f = dynamic_cast<Floor*>(src))
                tiles[i][j] = new Floor(*f);
            else if (auto d = dynamic_cast<Door*>(src))
                tiles[i][j] = new Door(*d);
            else if (auto s = dynamic_cast<Switch*>(src))
                tiles[i][j] = new Switch(*s);
            else if (auto p = dynamic_cast<Pit*>(src))
                tiles[i][j] = new Pit(*p);
            else if (auto r = dynamic_cast<Ramp*>(src))
                tiles[i][j] = new Ramp(*r);
            else if (auto po = dynamic_cast<Portal*>(src))
                tiles[i][j] = new Portal(*po);
            else if (auto lc = dynamic_cast<LevelCharger*>(src))
                tiles[i][j] = new LevelCharger(*lc);
            else if(auto lo = dynamic_cast<LootChest*>(src))
                tiles[i][j] = new LootChest(*lo);
        }
    }
    return *this;
}


int Level::get_height() const{
    return height;
}
int Level::get_width() const{
    return width;
}
Tile *Level::getTile(int row, int col){
    if(row>=0 && row < height && col >= 0 && col < width){
        return tiles[row][col];
    }
    return nullptr;
}
const Tile *Level::getTile(int row, int column) const{
    if(row>=0 && row < height && column >= 0 && column < width){
        return tiles[row][column];
    }
    return nullptr;
}
void Level::placeCharacter(Character *c, int row, int col){
    Tile* neu = getTile(row,col);
    if(neu != nullptr){
        for(auto* chc : characters){
            if(chc == c) return;
        }
        neu->setCharacter(c);
        c->setTile(neu);
        characters.push_back(c);
    }
}
vector<vector<Tile *>>& Level::get_tiles(){
    return tiles;
}
void Level::set_tile(int i, int j,Tile* tile){
    tiles[i][j] = tile;
}
void Level::set_height(int h){
    height = h;
}
void Level::setwidth(int w){
    width = w;
}

vector<Character*>& Level::get_characters(){
    return characters;
}
void Level::cleanDeadCharacters()
{
    for(auto it = characters.begin(); it != characters.end(); )
    {
        Character* c = *it;
        if(!c) continue;
        if(c->isDead())
        {
            if(c->getTile())
                c->getTile()->setCharacter(nullptr);

            if(c->get_isPlayer())
            {
                c->get_game()->remove_hero();

            }

            delete c;

            it = characters.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

DungeonCrawler* Level::get_game() const{
    return game;
}
void Level::set_game(DungeonCrawler* g){
    game = g;
}

//Graph

void Level::buildGraph(){
    nodes.clear();
    edges.clear();
    for(int i = 0 ; i < height ; i++){
        for(int j = 0 ; j < width ; j++){
            Node node;
            Tile* tile = tiles[i][j];

            if(!tile) continue;
            if(tile->getTexture() == "#") continue;

            node.tile = tile;
            nodes.push_back(node);
        }
    }
    static const int dr[8] = { 1, 1, 1, 0, 0, -1, -1, -1 };
    static const int dc[8] = { -1, 0, 1, -1, 1, -1, 0, 1 };

    for (auto& n : nodes) {
        int r = n.tile->getRow();
        int c = n.tile->getColumn();

        for (int k = 0; k < 8; ++k) {
            Tile* nt = getTile(r + dr[k], c + dc[k]);
            if (!nt) continue;
            if (nt->getTexture() == "#") continue;

            Node* toNode = get_node(nt);
            if (toNode) {
                Edge e;
                e.from = &n;
                e.to   = toNode;
                edges.push_back(e);
            }
        }
    }
}

Level::Node* Level::get_node(Tile* t){
    for(auto& node : nodes){
        if(node.tile == t)
            return &node;
    }
    return nullptr;
}

void Level::bfs(Tile* start)
{
    if (!start) return;

    Level::Node* startNode = get_node(start);
    if (!startNode) return;

    for (auto& n : nodes) {
        n.color = 0;
        n.distance = std::numeric_limits<int>::max();
        n.parent = nullptr;
    }

    startNode->color = 1;
    startNode->distance = 0;
    startNode->parent = nullptr;

    std::queue<Level::Node*> q;
    q.push(startNode);

    while (!q.empty()) {
        Level::Node* u = q.front();
        q.pop();

        for (auto& e : edges) {
            if (e.from != u) continue;

            Level::Node* v = e.to;
            if (v->color == 0) {
                v->color = 1;
                v->distance = u->distance + 1;
                v->parent = u;
                q.push(v);
            }
        }

        u->color = 2;
    }
}
std::vector<Tile*> Level::getPath(Tile* from, Tile* to)
{
    std::vector<Tile*> path;
    if (!from || !to) return path;

    buildGraph();
    bfs(from);

    Level::Node* startNode = get_node(from);
    Level::Node* endNode   = get_node(to);

    if (!startNode || !endNode) return path;

    if (endNode->parent == nullptr && endNode != startNode)
        return path;

    Level::Node* cur = endNode;
    while (cur) {
        path.push_back(cur->tile);
        if (cur == startNode) break;
        cur = cur->parent;
    }

    std::reverse(path.begin(), path.end());
    return path;
}

// json file

void Level::saveToJson(json& j){
    j["board"]["layouts"] = json::array();
    j["doors"] = json::array();
    j["switches"] = json::array();
    j["portals"] = json::array();
    j["LevelChangers"] = json::array();
    j["characters"] = json::array();
        for(int i = 0 ; i < height ; i++){
        string row;
        for(int j = 0 ; j < width ; j++){
            if(tiles[i][j]){
                row += tiles[i][j]->getTexture();
            }
            else{
                continue;
            }
        }
        j["board"]["layouts"].push_back(row);
    }

        for (int i = 0; i < height; i++) {
            for (int jcol = 0; jcol < width; jcol++) {

                if (!tiles[i][jcol]) continue;


                if (tiles[i][jcol]->getTexture() == "X" ||
                    tiles[i][jcol]->getTexture() == "/") {

                    json jd;
                    jd["row"]  = i;
                    jd["col"]  = jcol;
                    jd["open"] = (tiles[i][jcol]->getTexture() == "/");

                    j["doors"].push_back(jd);
                }
//portas

                if(tiles[i][jcol]->getTexture() == "O"){
                    Portal* p = dynamic_cast<Portal*>(tiles[i][jcol]);
                    if(!p)continue;

                    Tile* des = p->getDestination();
                    int to_row = des->getRow();
                    int to_col = des->getColumn();

                    json d;

                    d["from_row"] = i;
                    d["from_col"] = jcol;
                    d["to_row"] = to_row;
                    d["to_col"] = to_col;

                    j["portals"].push_back(d);
                }

                //switches
                if(tiles[i][jcol]->getTexture() == "?"){
                    Switch* s = dynamic_cast<Switch*>(tiles[i][jcol]);
                    if(!s) continue;
                    json j_s;
                    j_s["row"] = i;
                    j_s["col"] = jcol;
                    j_s["doors"] = json::array();

                    const auto& obs = s->getObservers();
                    for(Passive* p : obs){
                        Door* door = dynamic_cast<Door*>(p);
                        if(!door) continue;
                        j_s["doors"].push_back({{"row",door->getRow()},{"col",door->getColumn()}});
                    }
                    j["switches"].push_back(j_s);
                }

                //levelchanger
                if(tiles[i][jcol]->getTexture() == "L"){
                    LevelCharger* lc = dynamic_cast<LevelCharger*>(tiles[i][jcol]);
                    if(!lc) continue;
                    Tile* desTile = lc->getTile_destination();
                    Level* desLevel = lc->getLevel_destination();

                    if(!desTile || !desLevel) continue;

                    json l_c;

                    l_c["from_row"] = i;
                    l_c["from_col"] = jcol;
                    l_c["to_row"] = 1;
                    l_c["to_col"] = 1;
                    l_c["to_level"] = game->getLevelIndex(desLevel);
                    l_c["from_level"] = game->getLevelIndex(this);
                    j["LevelChangers"].push_back(l_c);
                }

//characters
                if(tiles[i][jcol]->hasCharacter()) {
                    Character* c = dynamic_cast<Character*>(tiles[i][jcol]->getCharacter());
                    AbstractController* controller = c->get_controller();

                    if(!c) continue;

                    json ch;
                    if(!controller){
                        ch["controller"] = "none";
                    }
                    else if(dynamic_cast<GuardController*>(controller)){
                        GuardController* gc = dynamic_cast<GuardController*>(controller);
                        ch["controller"] = "guard";
                        ch["pattern"] = gc->get_pattern();
                    }
                    else if(dynamic_cast<AttackController*>(controller)){
                        ch["controller"] = "attack";
                    }
                    ch["row"] = i;
                    ch["col"] = jcol;
                    ch["player"] = (c->get_isPlayer());
                    ch["stamina"] = c->get_stamina();
                    ch["strength"] = c->get_strength();

                    j["characters"].push_back(ch);
                }
        }
        }
}
void Level::loadFromJson(const json& j)
{
    if(!game) return;

    for(auto& row : tiles){
        for(Tile* t : row){
            delete t;
        }
    }
    tiles.clear();

    for(Character* c : characters){
        delete c;
    }
    characters.clear();

    auto layout = j["board"]["layouts"];

    height = (int)layout.size();
    width = 0;
    for(const auto& r : layout){
        int len = (int)r.get<std::string>().size();
        if(len > width) width = len;
    }

    tiles.resize(height);

    for(int i = 0; i < height; i++){
        tiles[i].resize(width, nullptr);

        std::string row = layout[i].get<std::string>();

        for(int col = 0; col < width; col++){
            char x = (col < (int)row.size()) ? row[col] : ' ';

            switch (x) {
            case '#': tiles[i][col] = new Wall("#", i, col); break;
            case 'O': tiles[i][col] = new Portal(i, col); break;
            case '.': tiles[i][col] = new Floor(".", i, col); break;
            case 'X': tiles[i][col] = new Door("X", i, col, false); break;
            case '?': tiles[i][col] = new Switch("?", i, col); break;
            case '_': tiles[i][col] = new Pit("_", i, col); break;
            case '<': tiles[i][col] = new Ramp("<", i, col); break;
            case 'L': tiles[i][col] = new LevelCharger("L", i, col); break;
            case '/': tiles[i][col] = new Door("/", i, col, true);break;
            case 'C': tiles[i][col] = new LootChest("C",i,col); break;
            default:  break;
            }
        }
    }

    auto inBounds = [&](int r, int c){
        return r >= 0 && r < height && c >= 0 && c < width;
    };

    for(auto& d : j["doors"]){
        int r = d["row"];
        int c = d["col"];
        bool open = d["open"];

        if(!inBounds(r,c)) continue;

        Door* door = dynamic_cast<Door*>(tiles[r][c]);
        if(door) door->set_open(open);
    }

    for(auto& s : j["switches"]){
        int r = s["row"];
        int c = s["col"];
        if(!inBounds(r,c)) continue;

        Switch* sw = dynamic_cast<Switch*>(tiles[r][c]);
        if(!sw) continue;

        for(auto& d : s["doors"]){
            int dr = d["row"];
            int dc = d["col"];
            if(!inBounds(dr,dc)) continue;

            Door* door = dynamic_cast<Door*>(tiles[dr][dc]);
            if(door) sw->attach(door);
        }
    }

    for(auto& p : j["portals"]){
        int fr = p["from_row"], fc = p["from_col"];
        int tr = p["to_row"],   tc = p["to_col"];

        if(!inBounds(fr,fc) || !inBounds(tr,tc)) continue;

        Portal* p1 = dynamic_cast<Portal*>(tiles[fr][fc]);
        if(p1) p1->setDestination(tiles[tr][tc]);
    }

    for(auto& lc : j["LevelChangers"]){
        int fr = lc["from_row"], fc = lc["from_col"];
        int tr = lc["to_row"],   tc = lc["to_col"];
        int to_level = lc["to_level"];


        LevelCharger* lch = dynamic_cast<LevelCharger*>(tiles[fr][fc]);
        if(!lch) continue;

        lch->setTile_destination(tiles[tr][tc]);
        lch->setLevel_destinatoin(game->getLevels()[to_level]);
    }

    for(auto& c : j["characters"]){
        int r = c["row"];
        int col = c["col"];
        bool isPlayer = c["player"];
        int stamina = c["stamina"];
        int strength = c["strength"];

        if(!inBounds(r,col)) continue;

        Character* ch;
        if(isPlayer){
            ch = new Character("@", strength, stamina, true);
        } else {
            ch = new Character("G", strength, stamina, false);
        }

        ch->set_game(game);
        placeCharacter(ch, r, col);
        ch->set_moveDirection(5);
    }
}
