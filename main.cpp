#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

const char CDfr[] = "receipt.txt";

struct menuItemType {
    string menuItem;
    double menuPrice;
};

void getData(vector<menuItemType>& menuList);
void showMenu(const vector<menuItemType>& menuList);
void orderChoices(const vector<menuItemType>& menuList, vector<int>& portions);
void printCheck(const vector<menuItemType>& menuList, const vector<int>& portions, ostream &out);

int main() {
    vector<menuItemType> menuList;
    getData(menuList);

    // creates a list of portions, one place for each dish, all start at 0
    vector<int> portions(menuList.size(), 0);

    cout << "=====================================================" << endl;
    cout << "        ☕  Sveiki atvykę į 'VybeCafe'  ☕   " << endl;
    cout << "           Skanaus pusryčių rytojaus!      " << endl;
    cout << "=====================================================" << endl;
    showMenu(menuList);
    cout << "=====================================================" << endl;
    orderChoices(menuList, portions);

    ofstream fr(CDfr);

    printCheck(menuList, portions, cout);
    printCheck(menuList, portions, fr);

    fr.close();

    return 0;
}

void getData(vector<menuItemType>& menuList){
    string menuLine;
    ifstream fd("menu.txt");

    // skips the first line, because it is a header
    getline(fd, menuLine);
    while (getline(fd, menuLine)) {
        // finds how much space before comma
        size_t comma = menuLine.find(',');
        // pulls out the text from the beggining till comma
        string title = menuLine.substr(0, comma);
        // pulls out the text after the comma and till the end
        string price = menuLine.substr(comma + 1);

        // creates an empty item for the dish
        menuItemType item;
        // puts the title into the item
        item.menuItem = title;
        // turns the price into a number and puts it into the item
        item.menuPrice = stod(price);
        // puts the item to the end of menu
        menuList.push_back(item);
    }

    fd.close();
}

void showMenu(const vector<menuItemType>& menuList){
    cout << fixed << setprecision(2);
    
    for (size_t i = 0; i < menuList.size(); i++){

        int extra = 0;
        for (char c : menuList[i].menuItem) {
            if (c < 0) {
                extra++;
    }
}
extra = extra / 2;
        cout << right << setw(3)<< i + 1 << " " << left << setw(40 + extra)<< menuList[i].menuItem << right << setw(6) << menuList[i].menuPrice << "€" << endl;
    }
}

void orderChoices(const vector<menuItemType>& menuList, vector<int>& portions){
    int menuChoice;
    int quantity;

    while (true) {
        cout << "Pasirinkite patiekalo numeri (0 - baigti uzsakyma): ";
        cin >> menuChoice;

        if (!cin){
            cout << "Neteisingas ivedimas. Iveskite skaiciu nuo 1 iki " << menuList.size() << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        if (menuChoice == 0) {
            // 0 ends the order
            break;
        } else if (menuChoice < 1 || menuChoice > (int)menuList.size()) {
            // wrong dish number, shows the allowed range and asks again
            cout << "Neteisingas numeris. Leistinas intervalas: nuo 1 iki " << menuList.size() << endl;
        } else {
            
            // asks for portions until the number is at least 1
            cout << "Iveskite '" << menuList[menuChoice - 1].menuItem<< "' porciju skaiciu: ";
            cin >> quantity;

            while (!cin || quantity < 1) {
                if (!cin) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
            cout << "Porciju skaicius turi buti sveikas skaicius, bent 1. Bandykite dar karta: ";
            cin >> quantity;
            }
            // saves the portions for this dish
            portions[menuChoice - 1] = quantity;

        cout << "-----------------------------------------------------" << endl;
        }
    }
}

void printCheck(const vector<menuItemType>& menuList, const vector<int>& portions, ostream &out){
    double fullItemPrice;
    double subtotal = 0;
    double tax = 0;
    out << fixed << setprecision(2);
        out << " " << endl;
        out << "  ┌──────────────────────────────────────────────┐" << endl;
        out << "  │           ☕  JŪSŲ UŽSAKYMAS  ☕             │" << endl;
        out << "  └──────────────────────────────────────────────┘" << endl;
        out << " " << endl;
        for (size_t i = 0; i < menuList.size(); i++) {
            if (portions[i] > 0){
                fullItemPrice = portions[i] * menuList[i].menuPrice;

                int extra = 0;
                for (char c : menuList[i].menuItem) {
                    if (c < 0) {
                        extra++;
                    }
                }
                extra = extra / 2;   

                out << right << setw(3) << portions[i] << " " << left << setw(40 + extra) << menuList[i].menuItem 
                    << right << setw(6) << fullItemPrice << "€" << endl;
                subtotal += fullItemPrice;
            } else {
                continue;
            }
        }
        out << " " << endl;

        tax = subtotal * 0.21;

            out << "Tarpine suma:    " << subtotal << "€" << endl;
            out << "Mokesciai (21%):  " << tax << "€" << endl;
            out << "Galutine suma:   " << subtotal + tax << "€" << endl;
}