#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct orderitem {
    string itemname;
    int quantity;
    float unitprice, subtotal;
};

struct table {
    int tablenumber;
    string waitername;
    string orderstatus;
    bool servicealert;
    orderitem ordereditems[4];
    int ordereditemcount;
    float currentbill;
};

const int TOTAL_TABLES = 4;

// Pre-loaded sample orders so Billing Module can run & test independently
table resturanttables[TOTAL_TABLES] = {
    {101, "Ali", "Served", false, {
        {"Zinger Burger", 2, 450.0, 900.0},
        {"Cold Drink", 2, 120.0, 240.0}
    }, 2, 1140.0},
    {102, "Sara", "Preparing in Kitchen", true, {
        {"Chicken Karahi", 1, 850.0, 850.0},
        {"Mint Margarita", 3, 180.0, 540.0}
    }, 2, 1390.0},
    {103, "Unassigned", "No Order", false, {}, 0, 0.0},
    {104, "Unassigned", "No Order", false, {}, 0, 0.0}
};

int getsafeintegerinput() {
    int numberinput;
    while (!(cin >> numberinput)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Please enter a valid number: ";
    }
    return numberinput;
}

int findtableindex(int enteredtablenumber) {
    for (int index = 0; index < TOTAL_TABLES; index++) {
        if (resturanttables[index].tablenumber == enteredtablenumber) {
            return index;
        }
    }
    return -1;
}

void viewalltablestatus() {
    cout << "\n==========================================================\n";
    cout << "                   ACTIVE TABLES OVERVIEW                 \n";
    cout << "==========================================================\n";
    cout << left << setw(8) << "Table" << setw(14) << "Waiter" << setw(24) << "Status" << "Bill (Rs.)\n";
    cout << "----------------------------------------------------------\n";

    for (int i = 0; i < TOTAL_TABLES; i++) {
        cout << left << setw(8) << resturanttables[i].tablenumber
             << setw(14) << resturanttables[i].waitername
             << setw(24) << resturanttables[i].orderstatus
             << "Rs. " << resturanttables[i].currentbill << endl;
    }
    cout << "==========================================================\n";
}

void generateandsettlebill(int tableindex) {
    if (resturanttables[tableindex].ordereditemcount == 0) {
        cout << "\nTable " << resturanttables[tableindex].tablenumber << " has no active orders to bill.\n";
        return;
    }

    float subtotal = resturanttables[tableindex].currentbill;
    float tax = subtotal * 0.05; // 5% GST
    float grandtotal = subtotal + tax;

    cout << "\n================================================\n";
    cout << "               FINAL CUSTOMER RECEIPT           \n";
    cout << "================================================\n";
    cout << "Table Number : " << resturanttables[tableindex].tablenumber << endl;
    cout << "Served By    : " << resturanttables[tableindex].waitername << endl;
    cout << "------------------------------------------------\n";
    cout << left << setw(20) << "Item" << setw(8) << "Qty" << setw(10) << "Price" << "Total\n";
    cout << "------------------------------------------------\n";

    for (int i = 0; i < resturanttables[tableindex].ordereditemcount; i++) {
        cout << left << setw(20) << resturanttables[tableindex].ordereditems[i].itemname
             << setw(8) << resturanttables[tableindex].ordereditems[i].quantity
             << setw(10) << resturanttables[tableindex].ordereditems[i].unitprice
             << resturanttables[tableindex].ordereditems[i].subtotal << endl;
    }

    cout << "------------------------------------------------\n";
    cout << "Subtotal     : Rs. " << fixed << setprecision(2) << subtotal << endl;
    cout << "GST (5%)     : Rs. " << tax << endl;
    cout << "GRAND TOTAL  : Rs. " << grandtotal << endl;
    cout << "================================================\n";

    char confirmcheckout;
    cout << "Confirm payment received and clear table? (y/n): ";
    cin >> confirmcheckout;

    if (confirmcheckout == 'y' || confirmcheckout == 'Y') {
        // Reset table data for next customers
        resturanttables[tableindex].waitername = "Unassigned";
        resturanttables[tableindex].orderstatus = "No Order";
        resturanttables[tableindex].servicealert = false;
        resturanttables[tableindex].ordereditemcount = 0;
        resturanttables[tableindex].currentbill = 0.0;
        cout << "Payment settled! Table " << resturanttables[tableindex].tablenumber << " is now free.\n";
    } else {
        cout << "Checkout cancelled. Bill remains open.\n";
    }
}

int main() {
    int choice;
    while (true) {
        cout << "\n=======================================\n";
        cout << "      MODULE 2: BILLING & CHECKOUT     \n";
        cout << "=======================================\n";
        cout << "1. View All Tables & Active Bills\n";
        cout << "2. Generate Receipt & Settle Bill\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        choice = getsafeintegerinput();

        if (choice == 0) {
            cout << "Exiting Billing Module. Goodbye!\n";
            break;
        }

        if (choice == 1) {
            viewalltablestatus();
        } else if (choice == 2) {
            cout << "\nEnter Table Number to Bill (101-104): ";
            int tablenum = getsafeintegerinput();
            int tableindex = findtableindex(tablenum);

            if (tableindex != -1) {
                generateandsettlebill(tableindex);
            } else {
                cout << "Invalid Table Number!\n";
            }
        } else {
            cout << "Invalid choice! Please select 0, 1, or 2.\n";
        }
    }
    return 0;
}

