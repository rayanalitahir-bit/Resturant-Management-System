#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include<cstdlib>
using namespace std;

// ==========================================
// DATA STRUCTURES & CONSTANTS
// ==========================================
const int TOTAL_TABLES = 4;
const int TOTAL_MENU_ITEMS = 6;
const int MAX_ORDER_ITEMS = 10;
const int TOTAL_WAITERS=2;
struct waiter{
	int waiterid;
	string waitername;
	int waiterpin;
};

struct orderitem {
    string itemname;
    int quantity;
    float unitprice;
    float subtotal;
};

struct table {
    int tablenumber;
    string waitername;
    string orderstatus;
    bool servicealert;
    string servicenote;
    orderitem ordereditems[MAX_ORDER_ITEMS];
    int ordereditemcount;
    float currentbill;
};

struct menuitem {
    int itemnumber;
    string itemcategory;
    string itemname;
    float itemprice;
};
waiter authorizedwaiters[TOTAL_WAITERS]=
{
	{11, "rayan", 1111},
	{22, "usman", 2222}
};

// ==========================================
// GLOBAL RESTAURANT DATA
// ==========================================
table restauranttables[TOTAL_TABLES] = {
    {101, "Unassigned", "No Order", false, "No note", {}, 0, 0.0},
    {102, "Unassigned", "No Order", false, "No note", {}, 0, 0.0},
    {103, "Unassigned", "No Order", false, "No note", {}, 0, 0.0},
    {104, "Unassigned", "No Order", false, "No note", {}, 0, 0.0}
};

menuitem restaurantmenu[TOTAL_MENU_ITEMS] = {
    {1, "Fast Food", "Zinger Burger", 450.0},
    {2, "Fast Food", "Club Sandwich", 400.0},
    {3, "Desi Food", "Chicken Biryani", 350.0},
    {4, "Desi Food", "Chicken Karahi", 850.0},
    {5, "Drinks", "Cold Drink", 120.0},
    {6, "Drinks", "Mint Margarita", 180.0}
};

// ==========================================
// HELPER FUNCTIONS
// ==========================================
int getsafeintegerinput() {
    int numberinput;
    while (!(cin >> numberinput)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Please enter a valid number: ";
    }
    return numberinput;
}
string securewaiterlogin()
{
	int enteredpin,enteredid;
	int maxattempt=3;
	for(int attempt=1;attempt< maxattempt;attempt++)
	{
		cout<<"\n============================================\n";
		cout<<"        SECURE WAITER LOGIN                   \n";
		cout<<"        Attemp "<< attempt <<"of "<<maxattempt<<"\n";
		cout<<"==============================================\n";
		cout<<"Enter Waiter ID: ";
		enteredid=getsafeintegerinput();
		cout<<"Enter 4-Digit Security PIN: ";
		enteredpin= getsafeintegerinput();
		
		for(int i=0;i<TOTAL_WAITERS;i++)
		{
			if(authorizedwaiters[i].waiterid==enteredid && authorizedwaiters[i].waiterpin==enteredpin)
			{
				cout<<"\n Access Granted! Welcomr,"<<authorizedwaiters[i].waitername<<".\n";
				return authorizedwaiters[i].waitername;
			}
		}
		cout<<"\n[ERROR] Invalid Waiter ID or Security PIN!\n";
	}
	return "LOCKED";
}
int findtableindex(int enteredtablenumber) {
    for (int index = 0; index < TOTAL_TABLES; index++) {
        if (restauranttables[index].tablenumber == enteredtablenumber) {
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

// ==========================================
// WAITER MODULE FUNCTIONS
// ==========================================
void displaycategorizedmenu() {
    string categorylist[3] = {"Fast Food", "Desi Food", "Drinks"};
    cout << "\n====================================================\n";
    cout << "                  RESTAURANT MENU                   \n";
    cout << "====================================================\n";
    cout << left << setw(6) << "No." << setw(22) << "Item Name" << "Price (Rs.)\n";
    cout << "----------------------------------------------------\n";

    for (int categoryindex = 0; categoryindex < 3; categoryindex++) {
        cout << "\n[" << categorylist[categoryindex] << "]\n";

        for (int itemindex = 0; itemindex < TOTAL_MENU_ITEMS; itemindex++) {
            if (restaurantmenu[itemindex].itemcategory == categorylist[categoryindex]) {
                cout << left << setw(6) << restaurantmenu[itemindex].itemnumber
                     << setw(22) << restaurantmenu[itemindex].itemname
                     << "Rs. " << restaurantmenu[itemindex].itemprice << endl;
            }
        }
    }
    cout << "====================================================\n";
}

void taketableorder(int tableindex, string activewaitername) {
    int selecteditemnumber;
    int itemquantity;
    char addmorechoice;

    restauranttables[tableindex].waitername = activewaitername;
    displaycategorizedmenu();

    do {
        if (restauranttables[tableindex].ordereditemcount >= MAX_ORDER_ITEMS) {
            cout << "Maximum item limit reached for this table!\n";
            break;
        }

        cout << "\nEnter Item Number (1-6): ";
        selecteditemnumber = getsafeintegerinput();

        if (selecteditemnumber < 1 || selecteditemnumber > TOTAL_MENU_ITEMS) {
            cout << "Invalid Item Number! Please choose between 1 and 6.\n";
        } else {
            cout << "Enter Quantity: ";
            itemquantity = getsafeintegerinput();

            if (itemquantity > 0) {
                int currentitemcount = restauranttables[tableindex].ordereditemcount;
                float unitprice = restaurantmenu[selecteditemnumber - 1].itemprice;
                float itemsubtotal = unitprice * itemquantity;

                // Save dish details inside the table's ordereditems array
                restauranttables[tableindex].ordereditems[currentitemcount].itemname = restaurantmenu[selecteditemnumber - 1].itemname;
                restauranttables[tableindex].ordereditems[currentitemcount].quantity = itemquantity;
                restauranttables[tableindex].ordereditems[currentitemcount].unitprice = unitprice;
                restauranttables[tableindex].ordereditems[currentitemcount].subtotal = itemsubtotal;

                restauranttables[tableindex].ordereditemcount++;
                restauranttables[tableindex].currentbill += itemsubtotal;
                restauranttables[tableindex].orderstatus = "Preparing in Kitchen";

                cout << "Added " << itemquantity << "x " << restaurantmenu[selecteditemnumber - 1].itemname
                     << " (Rs. " << itemsubtotal << ") to Table " << restauranttables[tableindex].tablenumber << ".\n";
            } else {
                cout << "Quantity must be at least 1.\n";
            }
        }
        cout << "Do you want to add another item? (y/n): ";
        cin >> addmorechoice;
        cin.ignore(1000,'\n');
    } while (addmorechoice == 'y' || addmorechoice == 'Y');

    cout << "\nOrder sent to Kitchen by Waiter " << activewaitername << "!\n";
    cout << "Table " << restauranttables[tableindex].tablenumber
         << " | Status: " << restauranttables[tableindex].orderstatus
         << " | Current Bill: Rs. " << restauranttables[tableindex].currentbill << endl;
}

void handletableservices(int tableindex) {
    int servicechoice;
    cout << "\n--- Table " << restauranttables[tableindex].tablenumber << " Services ---\n";
    cout << "1. Show Guest Wi-Fi Password\n";
    cout << "2. Send Service Note (Water, Extra Plates, Help)\n";
    cout << "Enter your choice: ";
    servicechoice = getsafeintegerinput();

    if (servicechoice == 1) {
        cout << "\nWi-Fi Network: Smart_Guest\n";
        cout << "Wi-Fi Password: staff123\n";
    } else if (servicechoice == 2) {
       cin.ignore(1000,'\n');// Clear newline from input buffer
        cout << "Enter service note details: ";
        getline(cin, restauranttables[tableindex].servicenote);
        restauranttables[tableindex].servicealert = true;
        cout << "\nService note sent for Table " << restauranttables[tableindex].tablenumber << "!\n";
    } else {
        cout << "Invalid Choice!\n";
    }
}

// ==========================================
// BILLING & CHECKOUT MODULE
// ==========================================
void generatebillandcheckout(int tableindex) {
    if (restauranttables[tableindex].ordereditemcount == 0) {
        cout << "\nNo active orders found for Table " << restauranttables[tableindex].tablenumber << "!\n";
        return;
    }

    int guests;
    double subtotal = restauranttables[tableindex].currentbill;
    double discount = 0.0;
    double taxableamount, gst, grandtotal;
    string promo;

    cout << "\n========================================\n";
    cout << "   CUSTOMER BILL - TABLE " << restauranttables[tableindex].tablenumber << "\n";
    cout << "   Waiter: " << restauranttables[tableindex].waitername << "\n";
    cout << "========================================\n";

    for (int i = 0; i < restauranttables[tableindex].ordereditemcount; i++) {
        cout << left << setw(20) << restauranttables[tableindex].ordereditems[i].itemname
             << "x" << setw(4) << restauranttables[tableindex].ordereditems[i].quantity
             << "Rs. " << restauranttables[tableindex].ordereditems[i].subtotal << endl;
             
    }

    cout << "----------------------------------------\n";
    cout << "Subtotal: Rs. " << subtotal << endl;

    cout << "Enter a promo code (welcome10 or none): ";
    cin >> promo;
    cin.ignore(1000,'\n');
    if (promo == "welcome10") {
        discount = subtotal * 0.10;
    }

    taxableamount = subtotal - discount;
    gst = taxableamount * 0.16; // 16% GST
    grandtotal = taxableamount + gst;

    cout << fixed << setprecision(2);
    cout << "Discount:   Rs. " << discount << endl;
    cout << "GST (16%):  Rs. " << gst << endl;
    cout << "Grand Total: Rs. " << grandtotal << endl;

    // Split bill among guests
    cout << "\nEnter number of guests to split bill: ";
    guests = getsafeintegerinput();
    if (guests <= 0) {
        cout << "Invalid number of guests! Defaulting to 1 guest.\n";
        guests = 1;
    }
    cout << "Each guest will pay: Rs. " << grandtotal / guests << endl;

    // Save receipt to sales.txt
    ofstream file("sales.txt", ios::app);
    if (!file) {
        cout << "Warning: Receipt could not be saved to file!\n";
    } else {
        file << fixed << setprecision(2);
        file << "\n========== RECEIPT ==========\n";
        file << "Table Number: " << restauranttables[tableindex].tablenumber << endl;
        file << "Waiter: " << restauranttables[tableindex].waitername << endl;

        for (int i = 0; i < restauranttables[tableindex].ordereditemcount; i++) {
            file << restauranttables[tableindex].ordereditems[i].itemname
                 << " x" << restauranttables[tableindex].ordereditems[i].quantity
                 << " = Rs. " << restauranttables[tableindex].ordereditems[i].subtotal << endl;
        }
        file << "Subtotal: " << subtotal << endl;
        file << "Discount: " << discount << endl;
        file << "GST: " << gst << endl;
        file << "Guests: " << guests << endl;
        file << "Revenue: " << grandtotal << endl;
        file << "=============================\n";
        file.close();
        cout << "\nReceipt saved successfully to sales.txt!\n";
    }

    // Reset table after checkout
    restauranttables[tableindex].waitername = "Unassigned";
    restauranttables[tableindex].orderstatus = "No Order";
    restauranttables[tableindex].servicealert = false;
    restauranttables[tableindex].servicenote = "No note";
    restauranttables[tableindex].ordereditemcount = 0;
    restauranttables[tableindex].currentbill = 0.0;

    cout << "Table " << restauranttables[tableindex].tablenumber << " has been reset and is now available.\n";
}

// ==========================================
// KITCHEN & MANAGER MODULE
// ==========================================
bool stafflogin() {
    string password;
    cout << "\nEnter staff password: ";
    cin >> password;
    if (password == "staff123") {
        cout << "Login Successful!\n";
        return true;
    } else {
        cout << "Incorrect password! Access denied.\n";
        return false;
    }
}

void managekitchenandalerts() {
    int choice;
    cout << "\n========================================\n";
    cout << "           KITCHEN DASHBOARD            \n";
    cout << "========================================\n";

    for (int i = 0; i < TOTAL_TABLES; i++) {
        cout << "\nTable Number: " << restauranttables[i].tablenumber << endl;
        cout << "Waiter: " << restauranttables[i].waitername << endl;
        cout << "Status: " << restauranttables[i].orderstatus << endl;
        cout << "Service Alert: " << (restauranttables[i].servicealert ? "YES" : "No")
             << " (" << restauranttables[i].servicenote << ")\n";

        if (restauranttables[i].ordereditemcount > 0) {
            cout << "Order Items:\n";
            for (int j = 0; j < restauranttables[i].ordereditemcount; j++) {
                cout << "  - " << restauranttables[i].ordereditems[j].itemname
                     << " x" << restauranttables[i].ordereditems[j].quantity << endl;
            }
        }

        if (restauranttables[i].orderstatus == "Preparing in Kitchen") {
            cout << "Mark this order as Served? (1 = Yes, 0 = No): ";
            choice = getsafeintegerinput();
            if (choice == 1) {
                restauranttables[i].orderstatus = "Served";
                cout << "Order for Table " << restauranttables[i].tablenumber << " marked as Served!\n";
            }
        }

        if (restauranttables[i].servicealert) {
            cout << "Clear service alert for this table? (1 = Yes, 0 = No): ";
            choice = getsafeintegerinput();
            if (choice == 1) {
                restauranttables[i].servicealert = false;
                restauranttables[i].servicenote = "No note";
                cout << "Service alert cleared!\n";
            }
        }
        cout << "----------------------------------------\n";
    }
}

void viewdailysales() {
    ifstream file("sales.txt");

    if (!file) {
        cout << "\nNo sales records found yet!\n";
        return;
    }

    string line;
    double totalrevenue = 0.0;
    cout << "\n========== SAVED SALES RECORDS ==========\n";
    while (getline(file, line)) {
        cout << line << endl;
        if (line.find("Revenue: ") == 0) {
            totalrevenue += stod(line.substr(9));
        }
    }
    cout << "\nTotal Daily Revenue: Rs. " << fixed << setprecision(2) << totalrevenue << endl;
    file.close();
}

// ==========================================
// MAIN FUNCTION
// ==========================================
int main() {
    int mainmenuchoice;
    int activetableindex = -1;
    string activewaitername = securewaiterlogin();
    if(activewaitername=="LOCKED")
    {
    	cout<<"\n[SECURITY LOCKED] Too many failed loginattempts. Systemshutting down!\n";
    	return 0;
	}

    
    cin.ignore(1000,'\n');
    cout<<"\nPress Enter to open Main Menu...";
    cin.get();
    system("cls");

    while (true) {
    	system("cls");
        cout << "\n========================================\n";
        cout << "      RESTAURANT MANAGEMENT SYSTEM      \n";
        cout << "      Active Waiter: " << activewaitername << "\n";
        cout << "========================================\n";
        cout << "1. Select Table & Take Food Order\n";
        cout << "2. View Categorized Menu\n";
        cout << "3. Table Services (Wi-Fi / Service Note)\n";
        cout << "4. Billing & Checkout\n";
        cout << "5. Kitchen & Manager Panel\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        mainmenuchoice = getsafeintegerinput();

        if (mainmenuchoice == 0) {
            cout << "Exiting program. Goodbye!\n";
            break;
        }
          system("cls");
        switch (mainmenuchoice) {
            case 1:
                activetableindex = selectactivetable();
                if (activetableindex != -1) {
                    taketableorder(activetableindex, activewaitername);
                }
                break;
            case 2:
                displaycategorizedmenu();
                break;
            case 3:
                activetableindex = selectactivetable();
                if (activetableindex != -1) {
                    handletableservices(activetableindex);
                }
                break;
            case 4:
                activetableindex = selectactivetable();
                if (activetableindex != -1) {
                    generatebillandcheckout(activetableindex);
                }
                break;
            case 5:
                if (stafflogin()) {
                    managekitchenandalerts();
                    viewdailysales();
                }
                break;
            default:
                cout << "Invalid choice! Please select between 0 and 5.\n";
                
		}
        
        cout<<"\nPress Enter to return to Main Menu...";
        
    }

    return 0;
}
