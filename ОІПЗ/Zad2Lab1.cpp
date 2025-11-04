/*#include <iostream>
#include <fstream>

using namespace std;

void checkValidInput() {
    if (cin.fail()) {
        throw "Incorrect input";
    }
}

void checkValidParams(int n, double a, double b, double h) {
    if (n < 2 || a > b || h <= 0) {
        throw "Input incorrect data";
    }
}

void checkOpenFile(ofstream& fout) {
    if (!fout.is_open()) {
        throw "Cannot open file";
    }
}

double calculateForOneX(double x, int n) {
    double y = 0;

    if (x < 0) {
        for (int i = 0; i <= n; i++) {
            double p = 1;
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

void calculateOnInterval(double a, double b, double h, int n, ofstream &out) {
    for (double i = a; i <= b; i += h) {
        cout << "when x = " << i << ",  result   =  " << calculateForOneX(i, n) << endl;
        if (out.is_open()) out << "when x = " << i << ", result  =  " << calculateForOneX(i, n) << endl;
    }
}

int main() {

    int n;

    double h, a, b;
    try {
         cout << "Enter a, b, h ";
         cin >> a >> b >> h;
         checkValidInput();
         cout << "Enter n (n >= 2) ";
         cin >> n; 
         checkValidInput();
         checkValidParams(n, a, b, h);

         char fileSave;
         cout << "Do you want to save results in file? (y/n) : ";
         cin >> fileSave;

         ofstream fout;
         if (fileSave == 'y' || fileSave == 'Y') {
             fout.open("lab2Zad2.txt");
             checkOpenFile(fout);
         }
         calculateOnInterval(a, b, h, n, fout);

    }
    catch(const char *ex){
        cout << ex << endl;
        return -1;
    }
    catch (...) {
        cout << "Unknown error " << endl;
        return -2;
    }
    return 0;

}
*/