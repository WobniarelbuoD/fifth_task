#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include "MenuItem.h"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;


//Prototype Functions
int getNumber();
int getPositiveNumber();
int getNumberInRange(int min, int max);


//Main
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    return 0;
}


//Functions
int getNumber() {
    string line;
    int number;

    while (true) {
        getline(cin, line);
        stringstream data(line);

        if (data >> number) {
            data >> ws;

            if (data.eof()) {
                return number;
            }
        }
        cout << "Iveskite sveikaji skaiciu: ";
    }
}

int getPositiveNumber() {
    int number = getNumber();

    while (number <= 0) {
        cout << "Iveskite skaiciu didesni uz 0: ";
        number = getNumber();
    }

    return number;
}

int getNumberInRange(int min, int max) {
    int number = getNumber();

    while (number < min || number > max) {
        cout << "Iveskite skaiciu nuo " << min << " iki " << max << ": ";
        number = getNumber();
    }

    return number;
}

