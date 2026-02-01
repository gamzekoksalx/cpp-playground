#include <iostream>
using namespace std;

int main() {
    int n1, n2, n3;

    cout << "Please enter three integers: ";

    // simple input validation
    if (!(cin >> n1 >> n2 >> n3)) {
        cout << "Invalid input. Please enter integer values only." << endl;
        return 1;
    }

    // allocate dynamic memory
    int* p1 = new int;
    int* p2 = new int;
    int* p3 = new int;

    // store values in dynamic memory
    *p1 = n1;
    *p2 = n2;
    *p3 = n3;

    // display values stored in variables
    cout << "\nValues in variables:" << endl;
    cout << "n1 = " << n1 << ", n2 = " << n2 << ", n3 = " << n3 << endl;

    // display values through pointers
    cout << "\nValues through pointers:" << endl;
    cout << "*p1 = " << *p1 << ", *p2 = " << *p2 << ", *p3 = " << *p3 << endl;

    // display pointer addresses
    cout << "\nPointer addresses:" << endl;
    cout << "p1 = " << p1 << ", p2 = " << p2 << ", p3 = " << p3 << endl;

    // free memory
    delete p1;
    delete p2;
    delete p3;

    return 0;
}
