#include "Staque.h"
#include <iostream>
#include <vector>
#include <ostream>
#include <algorithm>
#include <utility>
using namespace std;



//კონსტრუქტორი
    Staque :: Staque() {
        head = nullptr;
        tail = nullptr;
        oddCounter = 0;
        evenCounter = 0;
    }

//კოპი კონსტრუქტორი
    Staque :: Staque(const Staque& original) {

        head = nullptr;
        tail = nullptr;
        oddCounter = 0;
        evenCounter = 0;

        if (original.head == nullptr) {
            return;
        }

        Node* current_original = original.head;
        Node* newListTail = nullptr;


        while (current_original != nullptr) {
            Node* newNode = new Node();
            newNode->data = current_original->data;
            newNode->next = nullptr;

            if (head == nullptr) {

                head = newNode;
                newNode->prev = nullptr;
                newListTail = head;
            } else {

                newListTail->next = newNode;
                newNode->prev = newListTail;
                newListTail = newNode;
            }

            current_original = current_original->next;
        }

        tail = newListTail;

        this->oddCounter = original.oddCounter;
        this->evenCounter = original.evenCounter;
        this->oddOrEven = original.oddOrEven;
    }


//მინიჭების ოპერატორი
    Staque &Staque::operator=(const Staque &original) {
        if (this == &original) {
            return *this;
        }

        this -> clear();
        Staque temp(original);

        swap(this->head, temp.head);
        swap(this->tail, temp.tail);
        swap(this->oddCounter, temp.oddCounter);
        swap(this->evenCounter, temp.evenCounter);
        swap(this->oddOrEven, temp.oddOrEven);


        return *this;
    }


//დესტრუქტორი.
    Staque :: ~Staque() {
        Node* current = head;

        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }

        head = nullptr;
        tail = nullptr;
    }



// ფუნქცია, რომელიც კენტ ან ლუწ რიცხვს სწორი მხრიდან ამატებს.
    void Staque::insert(int data) {

        if (this->exists(this->head,data)) {
            cout << "Member already exists\n";
            return;
        }

        bool dataIsEven = data % 2 == 0;



        Node* newNode = new Node();
        newNode->data = data;
        newNode->next = nullptr;
        newNode->prev = nullptr;

       if (head == nullptr) {
           head = newNode;
           tail = newNode;
       }else {
           if (!dataIsEven) {
               newNode->next = head;
               head->prev = newNode;
               head = newNode;

           }else {
               newNode->prev = tail;
               tail->next = newNode;
               tail = newNode;

           }
       }

        if (!dataIsEven) {
            oddCounter++;

        }else {
            evenCounter++;

        }
        oddOrEven.push_back(dataIsEven);
    }





// ფუნქცია, რომელიც ლუწ ან კენტ რიცხვს შლის.
    void Staque::remove(int count_odd, int count_even, int count_total) {
        for (int i = 0; i < count_odd; ++i) {
            if (oddCounter > 0) {
                popOdd();
            } else {
                cout << "Not enough odd numbers to remove.\n";
                break;
            }
        }

        for (int i = 0; i < count_even; ++i) {
            if (evenCounter > 0){
                popEven();
            }else {
                cout << "Not enough even numbers to remove.\n";
                break;
            }

        }


        int total = oddCounter + evenCounter;

        if (count_total > total) {
            cout << "List does not have enough Elements\n";
            this->clear();
            return;
        }


        for (int i = 0; i < count_total; ++i) {
            if (oddOrEven.empty()) {
                break;
            }

            bool lastElement = oddOrEven.back();
            if (lastElement) {
                popEven();
            }else {
                popOdd();
            }

        }



    }




    //სიის გასაწმენდი ფუნქცია.

    void Staque::clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current ->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        oddCounter = 0;
        evenCounter = 0;
        oddOrEven.clear();
    }



    //კენტი რიცხვის ამოსაშლელი ფუნქცია.
    void Staque::popOdd() {
        if (oddCounter == 0) {
            return;
        }

        Node* temp = head;
        head = head->next;

        if (head) {
            head->prev = nullptr;
        }else {
            tail = nullptr;
        }

        delete temp;
        oddCounter--;
        auto findFalse = find(oddOrEven.rbegin(), oddOrEven.rend(), false);

        if (findFalse != oddOrEven.rend()) {
            oddOrEven.erase(prev(findFalse.base()));
        }
    }




    //ლუწი რიცხვის ამოსაშლელი ფუნქცია.
    void Staque::popEven() {

            if (evenCounter == 0) {
                return;
            }
            Node* temp = tail;
            tail = tail->prev;

            if (tail) {
                tail->next = nullptr;
            }else {
                head = nullptr;
            }

            delete temp;
            evenCounter--;
        auto findTrue = find(oddOrEven.rbegin(), oddOrEven.rend(), true);
        if (findTrue != oddOrEven.rend()) {
            oddOrEven.erase(prev(findTrue.base()));
        }
    }



    // მოცემულია ბულ ფუნქცია, რომელიც აბრნუნებს არის თუ არა რაიმე რიცხვი სიის ელემენტი.

    bool Staque::searchForElement(int data) {
        bool elementIsEvenOrOdd = data % 2 == 0;
        if (elementIsEvenOrOdd) {
            Node* current = tail;
            while (current != nullptr && current->data % 2 == 0) {
                if (current->data == data) {
                    return true;
                }
                current = current->prev;
            }
        }else {
            Node* current = head;
            while (current != nullptr && current->data % 2 != 0) {
                if (current->data == data) {
                    return true;
                }
                current = current->next;
            }

        }
        return false;
    }

    // ფუნქცია პოულობს ბოლო წეწვრს.

    int Staque::findLastMember() {
        if (oddOrEven.empty() ) {
            cout << "List is empty\n";
            return false;
        }
        bool lastIsoddOrEven = oddOrEven.back();

        if (lastIsoddOrEven) {
            return tail->data;
        }else {
            return head->data;
        }
    }

    // კოპდი აბრუნებს ვექტორს, რომელიც შეიცავს მხოლოდ კენტ ან ლუწ რიცხვებს, რასაც ვწყვეტთ ენუმის საშუალებით.

    void Staque::getEvenOrOddValues(odd_or_even userChoice) {
        if (userChoice == odd_or_even::EVEN) {
            evenValues.clear();
            Node* current = tail;

            while (current != nullptr && current->data % 2 == 0) {
                evenValues.push_back(current->data);
                current = current->prev;
            }
            reverse(evenValues.begin(), evenValues.end());

            for (int  v : evenValues) {
                cout << v << " ";
            }
        }else if (userChoice == odd_or_even::ODD) {
            oddValues.clear();
            Node* current = head;
            while (current != nullptr && current ->data % 2 != 0) {
                oddValues.push_back(current->data);
                current = current->next;
            }

        }
    }



    bool Staque::exists(Node* head, int data) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data == data) {
                return true;
            }
            current = current->next;
        }

        return false;


    }



    ostream& operator<<(ostream& os, const Staque& original) {
        if (original.head == nullptr) {
            os << "List is empty\n";
        }else {
            Node* current = original.head;
            os << "(";
            while (current != nullptr) {
                os << current->data;
                if (current->next != nullptr) {
                    os << " -> ";
                }
                current = current->next;

            }
            os << ")";
        }
        return os;
    }
