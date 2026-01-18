#include <iostream>
using namespace std;

void increment(int* x) {
    *x = *x + 1;
}

void swapValues(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int value = 10;
    int* ptr = &value;

    cout << "Value: " << value << endl;
    cout << "address of the value: " << &value << endl;
    cout << "ptr (address it holds): " << ptr << endl;
    cout << "value via ptr: " << *ptr << endl;
    
    *ptr = 20;
    cout << "value after modification via ptr: " << value << endl;

    increment(ptr);
    cout << "value after increment(): " << value << endl;

    int x = 5;
    int y = 9;

    cout << "before the swap: x = " << x << " y = " << y << endl;
    swapValues(&x, &y);
    cout << "After swap: x = " << x << " y = " << y << endl;

    int arr[3] = {1, 2, 3};
    int* p = arr;

    cout << "array elements via pointer arithmetic: " << endl;
    for (int i = 0; i < 3; i++) {
        cout << *(p + i) << endl;
    }

    return 0;
}