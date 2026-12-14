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
int countRows(ifstream &file);
bool getData(MenuItem* &menuList, int &menuSize);
bool checkRow(string line, MenuItem &item);
void showMenu(const MenuItem* menuList, int menuSize);
void takeOrder(const MenuItem* menuList, int menuSize, int* quantities);
void printCheck(const MenuItem* menuList, int menuSize, const int* quantities);


//Main
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    MenuItem* menuList = nullptr;
    int menuSize = 0;

    if (!getData(menuList, menuSize)) {
        return 0;
    }

    int* quantities = new int[menuSize]();

    takeOrder(menuList, menuSize, quantities);
    printCheck(menuList, menuSize, quantities);

    delete[] quantities;
    delete[] menuList;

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
        cout << "Įveskite sveikajį skaičių: ";
    }
}

int getPositiveNumber() {
    int number = getNumber();

    while (number <= 0) {
        cout << "Įveskite skaičių didesnį uz 0: ";
        number = getNumber();
    }

    return number;
}

int getNumberInRange(int min, int max) {
    int number = getNumber();

    while (number < min || number > max) {
        cout << "Įveskite skaičių nuo " << min << " iki " << max << ": ";
        number = getNumber();
    }

    return number;
}

int countRows(ifstream &file) {
    string line;
    int count = 0;

    while (getline(file, line)) {
        count++;
    }

    return count;
}

bool getData(MenuItem* &menuList, int &menuSize) {
    ifstream file("meniu.txt");

    if (!file.is_open()) {
        cout << "Nepavyko atidaryti meniu failo." << endl;
        return false;
    }

    string line;
    getline(file, line);

    menuSize = countRows(file);

    if (menuSize == 0) {
        cout << "Meniu nėra patiekalų." << endl;
        return false;
    }

    file.clear();
    file.seekg(0);
    getline(file, line);

    menuList = new MenuItem[menuSize];

    for (int i = 0; i < menuSize; i++) {
        if (!getline(file, line) || !checkRow(line, menuList[i])) {
            cout << "Neteisingas failo formatas eilutėje: " << i + 2 << endl;

            delete[] menuList;
            menuList = nullptr;
            menuSize = 0;

            return false;
        }
    }

    file.close();

    return true;
}

bool checkRow(string line, MenuItem &item) {
    stringstream data(line);
    string name;
    string priceText;
    double price;

    if (!getline(data, name, ',') || !getline(data, priceText)) {
        return false;
    }

    if (name.empty()) {
        return false;
    }

    stringstream priceStream(priceText);

    if (!(priceStream >> price) || price <= 0) {
        return false;
    }

    priceStream >> ws;

    if (!priceStream.eof()) {
        return false;
    }

    item.setName(name);
    item.setPrice(price);

    return true;
}

void showMenu(const MenuItem* menuList, int menuSize) {
    cout << "--- Pusryčiu meniu ---" << endl;
    cout << fixed << setprecision(2);

    for (int i = 0; i < menuSize; i++) {
        cout << i + 1 << ". " << menuList[i].getName() << " - " << menuList[i].getPrice() << " EUR" << endl;
    }

    cout << "0. Baigti užsakymą" << endl;
}

void takeOrder(const MenuItem* menuList, int menuSize, int* quantities) {
    while (true) {
        showMenu(menuList, menuSize);
        cout << "\nPasirinkite patiekalą: ";
        int choice = getNumberInRange(0, menuSize);

        if (choice == 0) {
            break;
        }

        cout << "Pasirinkta: " << menuList[choice - 1].getName() << endl;
        cout << "Įveskite porcijų kiekį: ";
        int quantity = getPositiveNumber();
        quantities[choice - 1] += quantity;
        cout << "Patiekalas pridėtas prie užsakymo." << endl;
    }
}

void printCheck(const MenuItem* menuList, int menuSize, const int* quantities) {
    double subtotal = 0;
    ostringstream receipt;
    receipt << fixed << setprecision(2);
    receipt << "\n========== UŽSAKYMO ČEKIS ==========" << endl;

    for (int i = 0; i < menuSize; i++) {
        if (quantities[i] > 0) {
            double itemTotal = menuList[i].getPrice() * quantities[i];
            subtotal += itemTotal;
            receipt << menuList[i].getName() << ":" << endl;
            receipt << quantities[i] << " x " << menuList[i].getPrice() << " EUR = " << itemTotal << " EUR" << endl;
            receipt << endl;
        }
    }

    double vat = subtotal * 0.21;
    double total = subtotal + vat;

    receipt << "------------------------------------" << endl;
    receipt << "Tarpine suma: " << subtotal << " EUR" << endl;
    receipt << "PVM (21%): " << vat << " EUR" << endl;
    receipt << "Galutinė suma: " << total << " EUR" << endl;
    receipt << "====================================" << endl;

    cout << receipt.str();

    ofstream file("receipt.txt");

    if (!file.is_open()) {
        cout << "Nepavyko išsaugoti čekio." << endl;
        return;
    }

    file << receipt.str();
    file.close();

    if (!file) {
        cout << "Nepavyko išsaugoti čekio." << endl;
        return;
    }

    cout << "Čekis išsaugotas receipt.txt faile." << endl;
}