#include "GuardController.h"

GuardController::GuardController(std::string pattern):
    pattern(pattern),index(0){}

int GuardController::move (){
    if(pattern.empty()) return 5;

    int direction = pattern[index] - '0';
    index++;
    if(index >= pattern.size())
        index = 0;

    return direction;
}

std::string GuardController::get_pattern() const{
    return pattern;
}
