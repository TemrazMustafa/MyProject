#ifndef TERMINALUI_H
#define TERMINALUI_H

#include "abstractView.h"
#include "abstractController.h"

class Level;

class TerminalUI : public AbstractView, public AbstractController {
public:
    TerminalUI();

    void draw(Level* level) override;
    int move() override;
};

#endif // TERMINALUI_H
