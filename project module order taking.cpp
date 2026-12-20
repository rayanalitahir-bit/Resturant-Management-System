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

struct menuitem {
    int itemnumber;
    string itemcategory;
    string itemname;
    float itemprice;
};

const int TOTAL_TABLES = 4;
const int TOTAL_MENU_ITEMS = 6;

table resturanttables[TOTAL_TABLES] = {
    {101, "Unassigned", "No Order", false, {}, 0, 0.0},
    {102, "Unassigned", "No Order", false, {}, 0, 0.0},
    {103, "Unassigned", "No Order", false, {}, 0, 0.0},
    {104, "Unassigned", "No Order", false, {}, 0, 0.0}
};

menuitem resturantmenu[TOTAL_MENU_ITEMS] = {
    {1, "Fast Food", "Zinger Burger", 450.0},
    {2, "Fast Food", "Club Sandwich", 400.0},
    {3, "Desi Food", "Chicken Biryani", 350.0},
    {4, "Desi Food", "Chicken Karahi", 850.0},
    {5, "Drinks", "Cold Drink", 120.0},
    {6, "Drinks", "Mint Margarita", 180.0}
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

int selectactivetable() {
    cout << "\nEnter Seated Guests' Table Number (101-104): ";
    int enteredtablenumber = getsafeintegerinput();
    int tableindex = findtableindex(enteredtablenumber);

    if (tableindex == -1) {
        cout << "Invalid Table Number! Please enter between 101 and 104.\n";
        return -1;
    }
    cout << "Table " << enteredtablenumber << " Selected Successfully.\n";
    return tableindex;
}

void displaycatagorizedmenu() {
    string categorylist[3] = {"Fast Food", "Desi Food", "Drinks"};
    cout << "\n==============================================\n";
    cout << "                RESTAURANT MENU               \n";
    cout << "==============================================\n";
    cout << left << setw(6) << "No." << setw(22) << "Item Name" << "Price (Rs.)\n";
    cout << "----------------------------------------------\n";

    for (int categoryindex = 0; categoryindex < 3; categoryindex++) {
        cout << "\n[" << categorylist[categoryindex] << "]\n";
        for (int itemindex = 0; itemindex < TOTAL_MENU_ITEMS; itemindex++) {
            if (resturantmenu[itemindex].itemcategory == categorylist[categoryindex]) {
                cout << left << setw(6) << resturantmenu[itemindex].itemnumber
                     << setw(22) << resturantmenu[itemindex].itemname
                     << "Rs. " << resturantmenu[itemindex].itemprice << endl;
            }
        }
    }
    cout << "==============================================\n";
}

void taketableorder(int tableindex, string activewaitername) {
    int selecteditemnumber;
    int itemquantity;
    char addmorechoice;

    resturanttables[tableindex].waitername = activewaitername;
    displaycatagorizedmenu();

    do {
        // Prevent array overflow (max 4 distinct items per table)
        if (resturanttables[tableindex].ordereditemcount >= 4) {
            cout << "\nMaximum limit of 4 items reached for this table!\n";
            break;
        }

        cout << "\nEnter Item Number (1-6): ";
        selecteditemnumber = getsafeintegerinput();

        if (selecteditemnumber < 1 || selecteditemnumber > TOTAL_MENU_ITEMS) {
            cout << "Invalid Item Number! Please Choose Between 1 and 6.\n";
        } else {
            cout << "Enter Quantity: ";
            itemquantity = getsafeintegerinput();

            if (itemquantity > 0) {
                int currentitemcount = resturanttables[tableindex].ordereditemcount;
                float unitprice = resturantmenu[selecteditemnumber - 1].itemprice;
                float itemsubtotal = unitprice * itemquantity;

                resturanttables[tableindex].ordereditems[currentitemcount].itemname = resturantmenu[selecteditemnumber - 1].itemname;
                resturanttables[tableindex].ordereditems[currentitemcount].quantity = itemquantity;
                resturanttables[tableindex].ordereditems[currentitemcount].unitprice = unitprice;
                resturanttables[tableindex].ordereditems[currentitemcount].subtotal = itemsubtotal;

                resturanttables[tableindex].ordereditemcount++;
                resturanttables[tableindex].currentbill += itemsubtotal;
                resturanttables[tableindex].orderstatus = "Preparing in Kitchen";

                cout << "Added " << itemquantity << "x " << resturantmenu[selecteditemnumber - 1].itemname
                     << " (Rs. " << itemsubtotal << ") to Table " << resturanttables[tableindex].tablenumber << ".\n";
            } else {
                cout << "Quantity must be at least 1.\n";
            }
        }
        cout << "Do you want to add another item? (y/n): ";
        cin >> addmorechoice;
    } while (addmorechoice == 'y' || addmorechoice == 'Y');

    cout << "\nOrder sent to Kitchen by Waiter " << activewaitername << "!\n";
    cout << "Table " << resturanttables[tableindex].tablenumber
         << " | Status: " << resturanttables[tableindex].orderstatus
         << " | Running Total: Rs. " << resturanttables[tableindex].currentbill << endl;
}

void handletableservices(int tableindex) {
    int servicechoice;
    cout << "\n--- Table " << resturanttables[tableindex].tablenumber << " Services ---\n";
    cout << "1. Show Guest Wi-Fi Password\n";
    cout << "2. Send Service Note (Water, Extra Plates, Help)\n";
    cout << "Enter your choice: ";
    servicechoice = getsafeintegerinput();

    if (servicechoice == 1) {
        cout << "\nWi-Fi Network: Smart_Guest\n";
        cout << "Wi-Fi Password: staff123\n";
    } else if (servicechoice == 2) {
        resturanttables[tableindex].servicealert = true;
        cout << "\nService note sent for Table " << resturanttables[tableindex].tablenumber << "!\n";
    } else {
        cout << "Invalid Choice!\n";
    }
}

int main() {
    int mainmenuchoice;
    int activetableindex = -1;
    string activewaitername;

    cout << "Enter Waiter First Name: ";
    cin >> activewaitername;

    while (true) {
        cout << "\n=======================================\n";
        cout << "       MODULE 1: ORDER TAKING          \n";
        cout << "=======================================\n";
        cout << "1. Select Table & Take Food Order\n";
        cout << "2. View Categorized Menu\n";
        cout << "3. Table Services (Wi-Fi / Service Note)\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        mainmenuchoice = getsafeintegerinput();

        if (mainmenuchoice == 0) {
            cout << "Exiting Order Module. Goodbye!\n";
            break;
        }

        switch (mainmenuchoice) {
            case 1:
                activetableindex = selectactivetable();
                if (activetableindex != -1) {
                    taketableorder(activetableindex, activewaitername);
                }
                break;
            case 2:
                displaycatagorizedmenu();
                break;
            case 3:
                activetableindex = selectactivetable();
                if (activetableindex != -1) {
                    handletableservices(activetableindex);
                }
                break;
            default:
                cout << "Invalid choice! Please select 0, 1, 2, or 3.\n";
        }
    }
    return 0;
}

