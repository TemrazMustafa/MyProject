#include "Active.h"
#include "Passive.h"

Active::Active(){}
void Active::attach(Passive* p){
    for(auto* ob : passiv_objekte){
        if(ob == p) return;
    }
    passiv_objekte.push_back(p);
}
void Active::detach(Passive* p){
    for(size_t i = 0 ; i < passiv_objekte.size() ; i++){
        if(passiv_objekte.at(i) == p){
            passiv_objekte.at(i) = passiv_objekte.back();
            passiv_objekte.pop_back();
        }
    }
}
void Active::activate(){
    for(auto* p : passiv_objekte){
        p->notify();
    }
}
const std::vector<Passive*>& Active::getObservers()const {return passiv_objekte;}
