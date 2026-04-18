#ifndef ABSTRACTCONTROLLER_H
#define ABSTRACTCONTROLLER_H

class Character;

class AbstractController{
protected:
    Character* owner;
public:
    AbstractController(Character* owner = nullptr);
    virtual ~AbstractController();
    virtual int move() = 0;
};

#endif // ABSTRACTCONTROLLER_H
