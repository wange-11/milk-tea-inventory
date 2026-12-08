#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Goods {
    int id;
    string name;
    double price;
    int stock;
    Goods* next;
};

int main() {
    cout << "===== Test System =====" << endl;

    ofstream outFile("goods.txt");
    if (outFile.is_open()) {
        outFile << "1 MilkTea 12.5 50" << endl;
        outFile << "2 Lemonade 8.0 3" << endl;
        outFile.close();
        cout << "Data saved to goods.txt" << endl;
    }
    else {
        cout << "File open failed!" << endl;
    }

    return 0;
}