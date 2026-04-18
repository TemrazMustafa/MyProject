#ifndef ABSTRACTVIEW_H
#define ABSTRACTVIEW_H

#include <qtmetamacros.h>
class Level;

class AbstractView{
public:
    AbstractView();
    virtual void draw(Level*) = 0;
};

#endif // ABSTRACTVIEW_H
