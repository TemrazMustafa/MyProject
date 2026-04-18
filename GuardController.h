#ifndef GUARDCONTROLLER_H
#define GUARDCONTROLLER_H
#include "abstractController.h"
#include <string>

class GuardController : public AbstractController {
    int index;
    std::string pattern;
public:
    GuardController(std::string pattern);
    std::string get_pattern() const;
    int move () override;
};

#endif // GUARDCONTROLLER_H
