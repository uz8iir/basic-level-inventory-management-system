#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>
using namespace std;

const int MAX_BILL_ITEMS = 50;

void clearScreen() {
    cout << "\033[2J\033[H" << flush;
}

void welcomeScreen() {
    clearScreen();
    cout << "========================================\n";
    cout << "   WELCOME TO INVENTORY & KHATA POS     \n";
    cout << "========================================\n";
    Sleep(1200);
}

bool password(string &setpassword, string &setusername) {
    int tries = 0, max = 3;
    string password, username;

    cout << "ENTER YOUR LOGIN DETAIL\n";
    cout << "WHAT IS YOUR USERNAME: ";
    getline(cin >> ws, username);
    cout << "WHAT IS YOUR PASSWORD: ";
    getline(cin >> ws, password);

    while (password != setpassword || setusername != username) {
        tries++;
        if (tries >= max) {
            cout << "too many tries\n";
            return false;
        }
        cout << "EITHER USERNAME OR PASSWORD IS WRONG! TRY AGAIN\n";
        Sleep(2000);
        clearScreen();
        cout << "enter correct username: ";
        getline(cin >> ws, username);
        cout << "enter the correct password: ";
        getline(cin >> ws, password);
    }

    cout << "WELCOME TO HOME PAGE\n";
    return true;
}

void addnamers(double price[], string name[], int sizen, int &count) {
    cout << "ENTER THE NAME AND PRICE OF PRODUCT\n";
    string tempn;
    double tempp;
    int addedNow = 0;

    for (int i = count; i < sizen; i++) {
        cout << "enter the name of product (q to stop): ";
        getline(cin >> ws, tempn);
        if (tempn == "q") break;
        cout << "enter the price of product: ";
        cin >> tempp;
        name[i] = tempn;
        price[i] = tempp;
        count++;
        addedNow++;
    }

    if (addedNow > 0) {
        cout << "oh yes, the products are added!\n";
    }
}

void billing(double price[], string name[], int count, double &dailySales) {
    if (count == 0) {
        cout << "[!] Add products first before making a bill.\n";
        return;
    }

    int billIndex[MAX_BILL_ITEMS];
    int billQty[MAX_BILL_ITEMS];
    double billLine[MAX_BILL_ITEMS];
    int itemsInBill = 0;

    double billTotal = 0.0;
    int choice, quantity;

    cout << "\n--- AVAILABLE PRODUCTS ---\n";
    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". " << name[i] << " - Rs. " << price[i] << "\n";
    }

    while (true) {
        cout << "\nEnter product # to add (0 to finish bill): ";
        cin >> choice;

        if (choice == 0) break;

        if (choice < 1 || choice > count) {
            cout << "Invalid item number.\n";
            continue;
        }

        cout << "Enter quantity: ";
        cin >> quantity;

        if (quantity <= 0) {
            cout << "Quantity must be greater than 0.\n";
            continue;
        }

        int idx = choice - 1;
        double lineAmount = price[idx] * quantity;
        billTotal += lineAmount;

        if (itemsInBill < MAX_BILL_ITEMS) {
            billIndex[itemsInBill] = idx;
            billQty[itemsInBill] = quantity;
            billLine[itemsInBill] = lineAmount;
            itemsInBill++;
        }

        cout << "Added " << quantity << " x " << name[idx]
             << " = Rs. " << lineAmount << "\n";
    }

    if (itemsInBill == 0) {
        cout << "No items in bill.\n";
        return;
    }

    cout << "\n+----------------------------------------+\n";
    cout << "|               RECEIPT                  |\n";
    cout << "+----------------------------------------+\n";
    for (int i = 0; i < itemsInBill; i++) {
        int idx = billIndex[i];
        cout << left << setw(18) << name[idx]
             << " x" << setw(3) << billQty[i]
             << " Rs. " << fixed << setprecision(2) << billLine[i] << "\n";
    }
    cout << "+----------------------------------------+\n";
    cout << "GRAND TOTAL: Rs. " << fixed << setprecision(2) << billTotal << "\n";

    dailySales += billTotal;
}

void khata(string namekhata[], string description[], int n, double paisaaa[], int &kcount) {
    string leave;
    for (int i = 0; i < n && kcount < 100; i++) {
        cout << kcount + 1 << " name of person who owes money: ";
        getline(cin >> ws, namekhata[kcount]);
        cout << "amount he owes: ";
        cin >> paisaaa[kcount];
        cout << "any description (0 to skip): ";
        cin >> leave;
        if (leave != "0") {
            getline(cin >> ws, description[kcount]);
        } else {
            description[kcount] = "none";
        }
        kcount++;
    }
}

void printkrnewala(string namekhata[], string description[], int kcount, double paisaaa[]) {
    for (int k = 0; k < kcount; k++) {
        cout << k + 1 << ". " << namekhata[k] << " | " << paisaaa[k] << " | " << description[k] << endl;
    }
}

int main() {
    welcomeScreen();

    string setusername, setpassword;
    cout << "SET YOUR USERNAME: ";
    getline(cin >> ws, setusername);
    cout << "SET YOUR PASSWORD: ";
    getline(cin >> ws, setpassword);
    clearScreen();

    if (!password(setpassword, setusername)) return 0;

    double price[10], dailySales = 0.0;
    string name[10];
    int prodCount = 0;

    string namekhata[100], description[100];
    double paisaaa[100];
    int kcount = 0;

    int choice;
    while (true) {
        cout << "\n1. Add Products\n2. Billing\n3. Add Khata\n4. View Khata\n5. Daily Sales\n0. Exit\nChoice: ";
        cin >> choice;
        if (choice == 0) break;

        if (choice == 1) addnamers(price, name, 10, prodCount);
        else if (choice == 2) billing(price, name, prodCount, dailySales);
        else if (choice == 3) {
            int n;
            cout << "how many khata records: ";
            cin >> n;
            khata(namekhata, description, n, paisaaa, kcount);
        }
        else if (choice == 4) printkrnewala(namekhata, description, kcount, paisaaa);
        else if (choice == 5) cout << "TOTAL DAILY SALES: Rs. " << fixed << setprecision(2) << dailySales << "\n";
    }
    return 0;
}
