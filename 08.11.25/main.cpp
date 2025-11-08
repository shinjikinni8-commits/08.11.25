#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Car {
    string model;
    int year;
    double price;
public:
    Car() {}
    Car(string mod, int y, double pr) {
        model = mod;
        year = y;
        price = pr;
    }

    void Print() {
        cout << model << "\t" << year << "\t" << price << endl;
    }

    void SaveFile(string filename) {
        ofstream out(filename);
        out << "Model: " << model << "\tYear: " << year << "\tPrice: " << price << "$\n";
        out.close();
    }

    void LoadFile(string filename) {
        ifstream in(filename);
        if (!in.is_open()) return;

        string line;
        if (getline(in, line)) {
            size_t m1 = line.find("Model: ") + 7;
            size_t m2 = line.find("\tYear: ", m1);
            model = line.substr(m1, m2 - m1);

            size_t y1 = line.find("Year: ", m2) + 6;
            size_t y2 = line.find("\tPrice: ", y1);
            year = stoi(line.substr(y1, y2 - y1));

            size_t p1 = line.find("Price: ", y2) + 7;
            size_t p2 = line.find("$", p1);
            price = stod(line.substr(p1, p2 - p1));
        }
        in.close();
    }
};

int main() {
    Car obj1("Audi A5", 2023, 30000);
    obj1.Print();
    obj1.SaveFile("Car.txt");

    Car obj2;
    obj2.LoadFile("Car.txt");
    obj2.Print();
}