#include "myList.h"
#include "level.h"
#include "myList.h"
#include <iostream>

using std::cout;
using std::endl;

myList::myList(){
    head = nullptr;
    tail = nullptr;
    count = 0;
}
myList::~myList(){
    while(!empty()) {
        pop_front();
    }
}
void myList::push_back(Level* l){
    Node* n = new Node(l);
    if(empty()){
    head = n;
    tail = n;
    }
    else{
        tail->next = n;
        n->prev = tail;
        tail = n;
    }
    count++;

}
void myList::push_front(Level* l){
    Node* n = new Node(l);
    if(empty()){
        head = n;
        tail = n;
    }
    else{
        n->next = head;
        head->prev = n;
        head = n;
    }
    count++;
}

void myList::pop_back(){
    Node* n = tail;
    if(empty()){
        throw std::runtime_error("List is empty!");
    }
    else{
        tail = tail->prev;
        tail->next = nullptr;
    }
    delete n;
    count--;
}
void myList::pop_front(){
    Node* n = head;
    if(empty()) throw std::runtime_error("List is empty!");
    else{
        head = head->next;
        head->prev = nullptr;
    }
    delete n;
    count--;
}

bool myList::empty() const{
    return count == 0;
}
std::size_t myList::size() const{
    return count;
}

void myList::remove(Level* l){
    if(empty()) throw std::runtime_error("List is empty");

    Node* curr = head;

    while(curr){
        if(curr->data == l){
            Node* toDelete = curr;
            Node* nextNode = curr->next;

            if(curr == head){
                head = curr->next;
            }
            if(curr == tail)
                tail = curr->prev;
            if(curr->prev){
                curr->prev->next = curr->next;
            }
            if(curr->next){
                curr->next->prev = curr->prev;
            }
            delete toDelete;
            count--;
            curr = nextNode;
        }
            else{
                curr = curr->next;
            }
}
}

myList::iterator myList::begin(){
    return iterator(head);
}

myList::iterator myList::end(){
    return iterator(nullptr);
}

myList::iterator::iterator(Node* current):current(current){}

myList::iterator& myList::iterator::operator++(){
    if(!current) throw std::runtime_error("Invalid iterator");
    if(!current->next)throw std::runtime_error("Invalid iterator");

    current = current->next;
    return* this;
}

myList::iterator& myList::iterator::operator--(){
    if(!current) throw std::runtime_error("Invalid iterator");
    if(!current->prev) throw std::runtime_error("Invalid interator");

    current = current->prev;
    return* this;
}

Level*& myList::iterator::operator*(){
    if(!current) throw std::runtime_error("Invalid iterator");
    return current->data;
}
bool myList::iterator::operator==(const iterator& other){
    return current == other.current;
}

bool myList::iterator::operator!=(const iterator& other){
    return current != other.current;
}
