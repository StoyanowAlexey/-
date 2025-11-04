/*#include <iostream>
#include <fstream>

using namespace std;

void checkValidInput() {
    if (cin.fail()) {
        throw "Incorrect input";
    }
}

void checkValidParams(int n) {
    if (n < 2) {
        throw "Input incorrect data";
    }
}

double calculate(double x, int n) {
    double y = 0;

    if (x < 0) {
        for (int i = 0; i <= n; i++) {
            int p = 1;
            for (int j = i; j <= n - 1; j++) {
                p *= (i * i + j);
            }
            y += p;
        }
    }
    else { // x >= 0
        for (int i = 1; i <= n - 2; i++) {
            y += (i - x);
        }
    }

    return y;
}

#ifndef UNIT_TEST
int main() {
    int n;
    double x;

    try {
        cout << "Enter x: ";
        cin >> x;
        checkValidInput();

        cout << "Enter n (n >= 2): ";
        cin >> n;
        checkValidInput();
        checkValidParams(n);

        cout << "y = " << calculate(x, n) << endl;

    }
    catch (const char* ex) {
        cout << ex << endl;
        return -1;
    }
    catch (...) {
        cout << "Unknown error" << endl;
        return -2;
    }

}
#endif
*/