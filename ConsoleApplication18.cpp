#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Dovidnyk {
public:
    string firma;
    string Owner;
    string phone;
    string adres;
    string diyalnist;

    void input() {
        cout << "Name firma: ";
        getline(cin, firma);
        cout << "Owner: ";
        getline(cin, Owner);
        cout << "Phone: ";
        getline(cin, phone);
        cout << "Adres: ";
        getline(cin, adres);
        cout << "Diyalnist: ";
        getline(cin, diyalnist);
    }

    void saveToFile() {
        ofstream file("dovidnyk.txt", ios::app);
        file << firma << "|"
            << Owner << "|"
            << phone << "|"
            << adres << "|"
            << diyalnist << endl;
        file.close();
    }

    static void showAll() {
        ifstream file("dovidnyk.txt");
        string line;
        cout << "\n--- Records ---\n";
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }

    static void search(int field, const string& key) {
        ifstream file("dovidnyk.txt");
        string line;
        while (getline(file, line)) {
            int count = 0;
            string temp = "";
            string fields[5];

            for (char c : line) {
                if (c == '|') {
                    fields[count++] = temp;
                    temp = "";
                }
                else {
                    temp += c;
                }
            }
            fields[count] = temp;

            if (fields[field] == key) {
                cout << line << endl;
            }
        }
        file.close();
    }
};

int main() {
    int choice;
    do {
        cout << "\n1 - Add record";
        cout << "\n2 - Show all records";
        cout << "\n3 - Seach by Firma";
        cout << "\n4 - Search by Owner";
        cout << "\n5 - Search by Phone";
        cout << "\n6 - Search by Diyalnist";
        cout << "\n0 - exit\n";
        cout << "Your choose: ";
        cin >> choice;
        cin.ignore();

        Dovidnyk d;
        string key;

        switch (choice) {
        case 1:
            d.input();
            d.saveToFile();
            break;
        case 2:
            Dovidnyk::showAll();
            break;
        case 3:
            cout << "Write name of Firma: ";
            getline(cin, key);
            Dovidnyk::search(0, key);
            break;
        case 4:
            cout << "Write name of Owner: ";
            getline(cin, key);
            Dovidnyk::search(1, key);
            break;
        case 5:
            cout << "Write Phone: ";
            getline(cin, key);
            Dovidnyk::search(2, key);
            break;
        case 6:
            cout << "Write Diyalnist: ";
            getline(cin, key);
            Dovidnyk::search(4, key);
            break;
        }
    } while (choice != 0);

    return 0;
}
