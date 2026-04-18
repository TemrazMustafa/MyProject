    #ifndef MYLIST_H
    #define MYLIST_H
    #include <cstddef>

    class Level;

    class myList
    {
    private:
        struct Node
        {
            Level* data;
            Node* next;
            Node* prev;
            Node(Level* d) : data(d) ,next(nullptr),prev(nullptr){}

        };
        Node* head;
        Node* tail;
        int count;

    public:
        myList();
        ~myList();
        void push_back(Level* l);
        void push_front(Level* l);

        void pop_back();
        void pop_front();

        bool empty() const;
        std::size_t size() const;

        void remove(Level* l);

        class iterator{
            Node* current;
        public:
            iterator(Node* current);
            iterator& operator++();
            iterator& operator--();
            Level*& operator*();
            bool operator==(const iterator&);
            bool operator!=(const iterator&);
        };
    public:
        iterator begin();
        iterator end();

    };

    #endif // MYLIST_H
