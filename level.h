#ifndef LEVEL_H
#define LEVEL_H
#include "tile.h"
#include <vector>
#include "dungeonCrawler.h"
#include <utility>

using namespace std;

class Level{
private:
    vector<vector<Tile*>> tiles;
    int height;
    int width;
    vector<Character*> characters;
    DungeonCrawler* game;
public:
    struct Node{
        Tile* tile;
        int color;
        int distance = numeric_limits<int>::max();
        Node* parent = nullptr;
    };

    struct Edge{
        Node* from;
        Node* to;
    };

    struct Spielbrett{
        vector<string> layouts;
    };

    struct DoorState{
        int row;
        int col;
        bool Isopen = false;
    };

    struct Switches{
        int row_switch;
        int col_switch;
        vector<pair<int,int>> doors;
    };

    struct Portals{
        int from_row;
        int to_row;

        int from_col;
        int to_col;
    };

    struct LevelChangers{
        int from_tileRow;
        int to_tileRow;

        int from_tileCol;
        int to_tileCol;

        int from_level;
        int to_level;
    };

    struct Characters_state{
        int row;
        int col;
        int stamina;
        int strength;
        string controller;
        string pattern;
        bool isPlayer;
    };

    struct LevelData{
        Spielbrett board;
        vector<DoorState> doors_data;
        vector<Switches> switches_data;
        vector<Portals> poratls_data;
        vector<LevelChangers> levelChangers_data;
        vector<Characters_state> characters_data;
    };

    Level();
    ~Level();
    Level(const Level& other) ;
    Level& operator=(const Level&);

    int get_height() const;
    int get_width() const;

    Tile *getTile(int row, int col);
    const Tile *getTile(int row, int col) const;

    void placeCharacter(Character *c, int row, int col);

    vector<vector<Tile*>>& get_tiles();
    const vector<vector<Tile*>>& get_tiles() const;

    void set_tile(int i, int j,Tile* tile);
    void set_height(int h);
    void setwidth(int w);
    void add_character(Character* C);
    vector<Character *> &get_characters();
    void cleanDeadCharacters();
    void set_game(DungeonCrawler* g);
    DungeonCrawler* get_game() const;
            //graph
    void buildGraph();
    Node* get_node(Tile* t);
    void bfs(Tile* start);
    std::vector<Tile*> getPath(Tile* from, Tile* to);
           //json
    void saveToJson(json& j);
    void loadFromJson(const json& j);
private:
    vector<Node> nodes;
    vector<Edge> edges;
};

#endif // LEVEL_H
