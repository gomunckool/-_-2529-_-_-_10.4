#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <vector>

using namespace std;

void showMenu();
void handleCreateFile(string& fileName);
void handleProcessFile(string& fileName);
void createInitialFile(const string& fileName);
void processAndSaveResults(const string& inputName, const string& outputName);
double findMaxPriceInLine(const string& line, string& originalData);

int getSafeInt();
double getSafeDouble();

int main() {
    string fileName = "";
    int choice;

    do {
        showMenu();
        choice = getSafeInt();

        switch (choice) {
            case 1:
                cout << "Vvedit nazvu fajlu: ";
                cin >> fileName;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                handleCreateFile(fileName);
                break;
            case 2:
                if (fileName.empty()) {
                    cout << "Spochatku vvedit nazvu (punkt 1).\n";
                } else {
                    handleProcessFile(fileName);
                }
                break;
            case 0:
                cout << "Vykhid.\n";
                break;
            default:
                cout << "Nevirnyj vybir.\n";
        }
    } while (choice != 0);

    return 0;
}

void showMenu() {
    cout << "\n--- MENU ---\n";
    cout << "1. Stvoryty fajl\n";
    cout << "2. Obrobyty dani\n";
    cout << "0. Vykhid\n";
    cout << "Vash vybir: ";
}

void handleCreateFile(string& fileName) {
    createInitialFile(fileName);
}

void handleProcessFile(string& fileName) {
    string outputName = "result_" + fileName;
    processAndSaveResults(fileName, outputName);
    cout << "Gotovo. Rezultat u: " << outputName << endl;
}

void createInitialFile(const string& fileName) {
    ofstream outFile(fileName);
    if (!outFile) {
        cout << "Pomylka fajlu!\n";
        return;
    }

    char proceed;
    do {
        string company;
        cout << "Firma: ";
        cin >> company;
        outFile << company;

        char addMore;
        do {
            string model;
            double price;
            cout << " Marka: ";
            cin >> model;
            cout << " Tsina: ";
            price = getSafeDouble();

            outFile << " " << model << " " << price;

            cout << " Sche auto dlia " << company << "? (y/n): ";
            cin >> addMore;
        } while (addMore == 'y' || addMore == 'Y');

        outFile << endl;
        cout << "Dodaity inshu firmu? (y/n): ";
        cin >> proceed;
    } while (proceed == 'y' || proceed == 'Y');

    outFile.close();
}

double findMaxPriceInLine(const string& line, string& originalData) {
    stringstream ss(line);
    string company, model;
    double price;
    double maxPrice = -1.0;

    if (!(ss >> company)) return maxPrice;
    originalData = company;

    while (ss >> model >> price) {
        if (price > maxPrice) {
            maxPrice = price;
        }
    }
    return maxPrice;
}

void processAndSaveResults(const string& inputName, const string& outputName) {
    ifstream inFile(inputName);
    ofstream outFile(outputName);

    if (!inFile || !outFile) {
        cout << "File error!\n";
        return;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        string temp;
        double maxP = findMaxPriceInLine(line, temp);
        outFile << line << " MAX_PRICE: " << maxP << endl;
    }

    inFile.close();
    outFile.close();
}

int getSafeInt() {
    int val;
    while (!(cin >> val)) {
        cout << "Vvedit chyslo: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return val;
}

double getSafeDouble() {
    double val;
    while (!(cin >> val)) {
        cout << "Vvedit tsinu (chyslo): ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return val;
}
