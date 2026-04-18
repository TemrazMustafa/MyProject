#ifndef ATTACKCONTROLLER_H
#define ATTACKCONTROLLER_H
#include "abstractController.h"
#include "level.h"
#include "character.h"


class AttackController : public AbstractController{
    Level* lvl;
    Character* character;
public:
    AttackController(Character* owner,Level* lvl,Character* target);
    ~AttackController();
    int move() override;
};

#endif // ATTACKCONTROLLER_H
