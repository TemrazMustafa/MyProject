#ifndef ACTIVE_H
#define ACTIVE_H
#include <vector>

using namespace std;

class Passive;
class Active{
protected:
    vector<Passive*> passiv_objekte;
public:
    Active();
    void attach(Passive*);
    void detach(Passive*);
    void activate();
    const std::vector<Passive*>& getObservers()const;
};

#endif // ACTIVE_H
