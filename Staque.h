#ifndef DATASTRUCTURESHW3_STAQUE_H
#define DATASTRUCTURESHW3_STAQUE_H

#include <iosfwd>
#include <vector>

struct Node {
    int data;
    Node* next;
    Node* prev;
};


enum class odd_or_even {
    ODD,
    EVEN
};


class Staque {
private:
    Node* head;
    Node* tail;
    int oddCounter;
    int evenCounter;
    void popOdd();
    void popEven();
    bool exists(Node* head, int data);
    std::vector<bool> oddOrEven;

public:
    Staque();
    Staque(const Staque& original);
    ~Staque();
    Staque& operator=(const Staque& original);
    friend std::ostream& operator<<(std::ostream& os, const Staque& original);
    std::vector<int> oddValues;
    std::vector<int> evenValues;
    void insert(int data);
    void remove(int count_odd = 0, int count_even = 0, int count_total = 0);
    bool searchForElement(int element);
    int findLastMember();
    void getEvenOrOddValues(odd_or_even userChoice);
    void clear();

};



#endif //DATASTRUCTURESHW3_STAQUE_H