#ifndef STATIONARYCONTROLLER_H
#define STATIONARYCONTROLLER_H
#include "abstractController.h"

class StationaryController : public AbstractController{
public:
    StationaryController();
    int move() override;
};

#endif // STATIONARYCONTROLLER_H
