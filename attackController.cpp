#include "attackController.h"
#include "tile.h"
#include <vector>

AttackController::AttackController(Character* owner,Level* lvl,Character* target) :
    AbstractController(owner),lvl(lvl),character(target){}

AttackController::~AttackController(){}

int AttackController::move(){
    if(!owner || !character) return 5;

    Tile* from = owner->getTile();
    Tile* to   = character->getTile();
    if(!from || !to) return 5;

    int dr = to->getRow()    - from->getRow();
    int dc = to->getColumn() - from->getColumn();

    if(dr == 0 && dc == 0) return 5;


    if(std::abs(dr) <= 1 && std::abs(dc) <= 1){
        if(dr == -1 && dc == -1) return 7;
        if(dr == -1 && dc == 0)  return 8;
        if(dr == -1 && dc == 1)  return 9;

        if(dr == 0  && dc == -1) return 4;
        if(dr == 0  && dc == 1)  return 6;

        if(dr == 1  && dc == -1) return 1;
        if(dr == 1  && dc == 0)  return 2;
        if(dr == 1  && dc == 1)  return 3;
    }

    std::vector<Tile*> path = lvl->getPath(from, to);
    if(path.size() < 2) return 5;

    Tile* next = path[1];

    int row = next->getRow()    - from->getRow();
    int col = next->getColumn() - from->getColumn();

    if(row == -1 && col == -1) return 9;
    if(row == -1 && col == 0)  return 8;
    if(row == -1 && col == 1)  return 7;

    if(row == 0  && col == -1) return 4;
    if(row == 0  && col == 1)  return 6;

    if(row == 1  && col == -1) return 1;
    if(row == 1  && col == 0)  return 2;
    if(row == 1  && col == 1)  return 3;

    return 5;
}
