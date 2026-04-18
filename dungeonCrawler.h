#ifndef DUNGEONCRAWLER_H
#define DUNGEONCRAWLER_H
#include <string>
class Character;
class GraphicalUI;
class Level;
#include <vector>
#include "json.hpp"

using json = nlohmann::json;

class DungeonCrawler {
private:
    GraphicalUI* ui;
    std::vector<Level*> levels;
    Character* hero;
    int currentlevel;
    Level* currentMap;
    void startNewGame();
public:
    DungeonCrawler();
    ~DungeonCrawler();
    void turn(int movingDir);
    GraphicalUI* getUI() const;
    const std::vector<Level*>&getLevels() const;
    Character* getCharacter() const;
    GraphicalUI* getGraphicalUI() const;
    void add_level(Level* level);
    int get_currentlevel() const;
    void set_currentlevel(int c);
    void set_currentMap(Level* l);
    int getLevelIndex(Level* lvl) const;
    void remove_hero();
    Level* get_current_Map() const;
    void spawnZombies();
    void saveGame(const std::string& filename);
    void loadGame(const std::string& filename);
};

#endif // DUNGEONCRAWLER_H
