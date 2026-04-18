#include "terminalUI.h"
#include "character.h"
#include "level.h"
#include "tile.h"
#include <iostream>
using namespace std;
TerminalUI::TerminalUI(){}
void TerminalUI::draw(Level* level){
    if(level == nullptr) return;
    for(int i = 0 ; i < level->get_height() ; i++){
        for(int j = 0 ; j < level->get_width() ; j++){
            const Tile* tile = level->getTile(i,j);
            if(tile == nullptr)
                continue;
            if(tile->hasCharacter()){
                Character* c = tile->getCharacter();
                if(c != nullptr){
                    cout << c->getTexture();
                } else {
                    cout << tile->getTexture();
                }
            } else {
                cout << tile->getTexture();
            }
        }
        cout << endl;
    }
}
int TerminalUI::move() {
    int input;
    cout << "Enter direction:" << endl;
    cout << "8 = up, 2 = down, 4 = left, 6 = right" << endl;
    cout << "5 = stay, 0 = quit" << endl;
    cout << "Your choice: ";
    cin >> input;
    return input;
}
