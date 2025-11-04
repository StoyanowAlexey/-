#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <algorithm>        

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

void checkOpenFile(ifstream& in) {
    if (!in.is_open()) {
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
// 0 - 10     2     -2  -  10 2
void calculateOnInterval(double a, double b, double h, int n, vector < vector <double> >& vec) {
    double x = a;
    for (int j = 0; j < (b - a) / h + 1; j++) {
        vec[0][j] = x;
        vec[1][j] = calculateForOneX(x, n);
        x += h;
    }
}
// -2 -1 0 1 2
// 13 13 1 0 -1
void printMatrixLikeTable(const vector<vector<double>>& vec) {
    cout << "  x  |";
    for (int j = 0; j < vec[0].size(); j++) {
        cout.width(6);
        cout << vec[0][j];
    }
    cout << endl;

    cout << "-----+";
    for (int j = 0; j < vec[0].size(); j++) {
        cout << "------";
    }
    cout << endl;

    cout << "  y  |";;
    for (int j = 0; j < vec[1].size(); j++) {
        cout.width(6);
        cout << vec[1][j];
    }
    cout << endl << endl;
}

void printMatrixLikeTableInFile(const vector<vector<double>>& vec, ofstream& out) {
    out << "  x  |";
    for (int j = 0; j < vec[0].size(); j++) {
        out.width(6);
        out << vec[0][j];
    }
    out << endl;

    out << "-----+";
    for (int j = 0; j < vec[0].size(); j++) {
        out << "------";
    }
    out << endl;

    out << "  y  |";
    for (int j = 0; j < vec[1].size(); j++) {
        out.width(6);
        out << vec[1][j];
    }
    out << endl << endl;
}

void printMatrix(const vector <vector <double>>& vec, ofstream& out) {
    for (int i = 0; i < vec[0].size(); i++) {
        cout << "when x = " << vec[0][i] << ",  y  =  " << vec[1][i] << endl;
        if (out.is_open()) out << "when x = " << vec[0][i] << ",  y  =  " << vec[1][i] << endl;
    }
    cout << endl << endl;
    out << endl << endl;
}

void readParametrsFromFile(double& a, double& b, double& h, int& n) {
    string fileName;
    cout << "Enter file name for read data (without .txt) ";
    cin >> fileName;
    // якшо вдруг не зрозумієте шо таке substr - то це метод який повертає частину рядка
    if (fileName.size() < 4 || fileName.substr(fileName.size() - 4) != ".txt") {
        fileName += ".txt";
    }

    ifstream in(fileName);
    checkOpenFile(in);
    if (!(in >> a >> b >> h >> n)) {
        throw "Incorrect data format in file ";
    }
    in.close();
}

void setCorrectFileSaveParametrs(ofstream& fout) {
    string fileSaveName;
    cout << "Write file name, where you want to save (without .txt) ";
    cin >> fileSaveName;
    // якшо вдруг не зрозумієте шо таке substr - то це метод який повертає частину рядка
    if (fileSaveName.size() < 4 || fileSaveName.substr(fileSaveName.size() - 4) != ".txt") {
        fileSaveName += ".txt";
    }
    fout.open(fileSaveName);
    checkOpenFile(fout);
}

double getSum(const vector<vector<double>>& vec) {
    double sum = 0;
    for (int j = 0; j < vec[1].size(); j++) {
        sum += vec[1][j];
    }
    return sum;
}

double getSrAref(const vector<vector<double>>& vec) {
    double sum = getSum(vec);
    return sum / vec[1].size();
}

void runInterface() {
    int n;
    double h, a, b;

    char readFromFile;
    cout << "Do you want to read from file (y - yes | n - no): ";
    cin >> readFromFile;

    if (readFromFile == 'y' || readFromFile == 'Y') {
        readParametrsFromFile(a, b, h, n);
    }
    else {
        cout << "Enter a, b, h: ";
        cin >> a >> b >> h;
        checkValidInput();

        cout << "Enter n (n >= 2): ";
        cin >> n;
        checkValidInput();
    }

    checkValidParams(n, a, b, h);

    int rows = 2, columns = static_cast<int>((b - a) / h) + 1;
    vector<vector<double>> vec(rows, vector<double>(columns));

    calculateOnInterval(a, b, h, n, vec);

    char fileSave;
    cout << "Do you want to save results in file? (y/n): ";
    cin >> fileSave;

    ofstream fout;
    if (fileSave == 'y' || fileSave == 'Y') {
        setCorrectFileSaveParametrs(fout);
    }

    printMatrix(vec, fout);

    char printTable;
    cout << "Do you want to see matrix like table? (y/n): ";
    cin >> printTable;

    if (printTable == 'y' || printTable == 'Y') {
        printMatrixLikeTable(vec);
        if (fout.is_open()) {
            printMatrixLikeTableInFile(vec, fout);
        }
    }

    char seeAnalyticData;
    cout << "Do you want to see more analytic data? (y | n) : ";
    cin >> seeAnalyticData;
    if (seeAnalyticData == 'y' || seeAnalyticData == 'Y') {
        double srAref = getSrAref(vec);
        double minVal = *min_element(vec[1].begin(), vec[1].end());
        double maxVal = *max_element(vec[1].begin(), vec[1].end());
        double sum = getSum(vec);
        cout << "Average value of y on the interval [" << a << "; " << b << "] is :         " << srAref << endl;
        cout << "Minimum value of y on the interval [" << a << "; " << b << "] is :         " << minVal << endl;
        cout << "Maximum value of y on the interval [" << a << "; " << b << "] is :         " << maxVal << endl;
        cout << "Sum of all y on the interval [" << a << "; " << b << "] is :               " << sum << endl;
        if (fout.is_open()) {
            fout << "Average value of y on the interval [" << a << "; " << b << "] is :     " << srAref << endl;
            fout << "Minimum value of y on the interval [" << a << "; " << b << "] is :     " << minVal << endl;
            fout << "Maximum value of y on the interval [" << a << "; " << b << "] is :     " << maxVal << endl;
            fout << "Sum of all y on the interval [" << a << "; " << b << "] is :               " << sum << endl;
        }
    }

    if (fout.is_open()) {
        cout << "Results saved to file successfully :)" << endl;
        fout.close();
    }
}

int main() {

    try {
        runInterface();
    }


    catch (const char* ex) {
        cout << ex << endl;
        return -1;
    }


    catch (...) {
        cout << "Unknown error " << endl;
        return -2;
    }
    return 0;

}