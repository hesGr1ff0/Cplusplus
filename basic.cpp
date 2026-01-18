#include <iostream>
using namespace std;

//Function (pass by value)
int square(int x) {
    return x * x;
}

//Function (pass by value)
void increment(int& x) {
    x++;
}

//Struct (data only)
struct Point {
    int x;
    int y;
};

//Class (Data & Behaviour)
class Counter {
    int value;
public:
    Counter(int start) {
        value = start;
    }

    void increase() {
        value++;
    }

    int get() const {
        return value;
    }
};

int main() {
    /*Variables and Data Types*/
    int a = 5;
    double b = 2.5;
    char c = 'Z';
    bool flag = true;

    cout << "a: " << a << ", b: " << b << ", c: " << c << ", flag: " << flag << "\n";

    /*------IF ELSE-----*/
    if (a > 3) {
        cout << "a is greater than 3\n";
    } else {
        cout << "a is not greater than 3\n";
    }

    /*-----LOOP-------*/
    for (int i = 0; i < 3; i++) {
        cout << "loop i = " << i << endl;
    }

    /*-----Function Call-------*/
    int result = square(a);
    cout << "square(a): " << result << "\n";

    /*----Reference--------*/
    increment(a);
    cout << "a after increment: " << a <<  "\n";

    /*----POINTER-----*/
    int* p = &a;
    cout << "value via pointer: " << *p << "\n";

    *p = 20;
    cout << "a after pointer modification: " << a << "\n";

    /*-----DYNAMIC MEMORY------*/
    int* heapValue = new int(100);
    cout << "heap value: " << *heapValue << "\n";
    delete heapValue;

    /*----STRUCT USAGE--------*/
    Point pt;
    pt.x = 3;
    pt.y = 4;
    cout << "Point: (" << pt.x << ", " << pt.y << ")\n";
    
    /*----CLASS USAGE-------*/
    Counter counter(10);
    counter.increase();
    counter.increase();
    cout << "Counter Value: " << counter.get() << "\n";

    return 0;

}