#include <iostream>
#include "Staque.h"
using namespace std;

int main() {

    Staque s;
    srand(time(NULL));
    for (int i = 0; i < 50; i++) {
        int x = (rand() % 100) + 1;
        s.insert(x);
    }
    cout << s << endl;

    Staque s2 = s;
    cout << s2 << endl;

    Staque s3;
    s3 = s;
    cout << s3 << endl;

    s.remove(10, 10, 0);
    cout << s << endl;

    s.remove(0, 20, 0);
    cout << s << endl;

    s.remove(0, 0, 30);
    cout << s << endl;

    cout << endl << endl;
    cout << "what element would you like to search for? " << endl;
    int n;
    cin >> n;

    if (s.searchForElement(n) == true) {
        cout << "List has element: " << n << endl;
    }else {
        cout << "Element not found" << endl;
    }

    cout << "\nOdd elements of List: " << endl;
    s3.getEvenOrOddValues(odd_or_even::EVEN);

    cout << endl;
    cout << s.findLastMember();

    return 0;
}