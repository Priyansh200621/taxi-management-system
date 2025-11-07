#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ===== CLASS 1: BASE CLASS DRIVER =====
class Driver {
protected:
    string name;
    long phone;
public:
    Driver() {
        name = "Unknown";
        phone = 0;
    }

    Driver(string n, long p) {
        name = n;
        phone = p;
    }

    virtual void getDetails() {
        cout << "Enter Driver Name: ";
        cin >> name;
        cout << "Enter Phone Number: ";
        cin >> phone;
    }

    virtual void showDetails() {
        cout << "Driver Name: " << name << " | Phone: " << phone;
    }

    virtual ~Driver() {}
};

// ===== CLASS 2: TAXI =====
class Taxi {
protected:
    int taxiNo;
    string model;
public:
    Taxi() {
        taxiNo = 0;
        model = "Default";
    }

    Taxi(int t, string m) {
        taxiNo = t;
        model = m;
    }

    void getTaxi() {
        cout << "Enter Taxi Number: ";
        cin >> taxiNo;
        cout << "Enter Taxi Model: ";
        cin >> model;
    }

    void showTaxi() {
        cout << "Taxi No: " << taxiNo << " | Model: " << model;
    }
};

// ===== CLASS 3: VIP DRIVER =====
class VIPDriver : public Driver {
    int experience;
public:
    VIPDriver() {
        experience = 10;
    }

    void getDetails() override {
        cout << "Enter VIP Driver Name: ";
        cin >> name;
        cout << "Enter Phone Number: ";
        cin >> phone;
        cout << "Years of Experience (Default 10): " << experience << endl;
    }

    void showDetails() override {
        cout << "VIP Driver Name: " << name << " | Phone: " << phone
             << " | Experience: " << experience << " years" << endl;
    }
};

// ===== CLASS 4: RIDE =====
class Ride : public Driver, public Taxi {
    string date;
    string destination;
    static int totalRides;
public:
    Ride() {
        date = "00/00/0000";
        destination = "Unknown";
        totalRides++;
    }

    // Function Overloading
    void bookRide() {
        cout << "Enter Driver Name: ";
        cin >> name;
        cout << "Enter Phone: ";
        cin >> phone;
        cout << "Enter Taxi Number: ";
        cin >> taxiNo;
        cout << "Enter Taxi Model: ";
        cin >> model;
        cout << "Enter Date (dd/mm/yyyy): ";
        cin >> date;
        cout << "Enter Destination: ";
        cin >> destination;

        ofstream fout("ride.txt", ios::app);
        if (fout) {
            fout << name << " " << phone << " " << taxiNo << " "
                 << model << " " << date << " " << destination << endl;
            fout.close();
            cout << "\n Ride Booked Successfully!\n";
        } else {
            cout << "\n Error: Could not open file for writing!\n";
        }
    }

    void bookRide(string n, long p, int t, string m, string d, string dest) {
        name = n;
        phone = p;
        taxiNo = t;
        model = m;
        date = d;
        destination = dest;
    }

    void showRide() {
        cout << "Driver: " << name << " | Phone: " << phone
             << " | Taxi: " << taxiNo << " | Model: " << model
             << " | Date: " << date << " | Destination: " << destination << endl;
    }

    static void showTotalRides() {
        cout << "\nTotal Rides (this session): " << totalRides << endl;
    }

    // Operator Overloading (+)
    Ride operator+(Ride r2) {
        Ride temp;
        temp.name = name + "_" + r2.name;
        temp.phone = phone + r2.phone;
        temp.taxiNo = taxiNo + r2.taxiNo;
        temp.model = model + "_" + r2.model;
        temp.date = "Merged";
        temp.destination = "CombinedRide";
        return temp;
    }

    ~Ride() {}
};

int Ride::totalRides = 0;

// ===== CLASS 5: ABSTRACT CLASS =====
class BaseMenu {
public:
    virtual void showMenu() = 0;
};

// ===== CLASS 6: TAXI MENU =====
class TaxiMenu : public BaseMenu {
public:
    void showMenu() override {
        cout << "\n---- TAXI MENU ----\n";
        cout << "1. Mini  - ₹10/km\n";
        cout << "2. Sedan - ₹15/km\n";
        cout << "3. SUV   - ₹20/km\n";
    }
};

// ===== CLASS 7: FRIEND FUNCTION =====
class Fare {
    float amount;
    friend void showFare(Fare);
public:
    Fare(float a = 0) {
        amount = a;
    }
};

void showFare(Fare f) {
    cout << "\nTotal Fare: ₹" << f.amount << endl;
}

// ===== TEMPLATE CLASS =====
template <class T>
class Manager {
    T arr[3];
public:
    void setItem(int i, T val) {
        if (i >= 0 && i < 3)
            arr[i] = val;
    }

    void showItems() {
        cout << "\nManagers: ";
        for (int i = 0; i < 3; i++)
            cout << arr[i] << " ";
        cout << endl;
    }
};

// ===== FILE CREATION FEATURE =====
void createCodeFile() {
    string filename;
    cout << "\nEnter filename to create (without extension): ";
    cin >> filename;
    filename += ".cpp";

    ofstream fout(filename);
    if (!fout) {
        cout << "\n Error creating file!\n";
        return;
    }

    // Write a simple demo C++ program into the file
    fout << "#include <iostream>\n";
    fout << "using namespace std;\n\n";
    fout << "int main() {\n";
    fout << "    cout << \"Hello from generated program!\" << endl;\n";
    fout << "    return 0;\n";
    fout << "}\n";

    fout.close();
    cout << "\n File '" << filename << "' created successfully!\n";
    cout << "You can open and compile it like a normal C++ file.\n";
}

// ===== MAIN FUNCTION =====
int main() {
    int choice;
    Ride r1, r2, r3;
    VIPDriver vip;
    TaxiMenu menu;
    Fare fare(850.75);
    Manager<string> manager;

    manager.setItem(0, "Amit");
    manager.setItem(1, "Neha");
    manager.setItem(2, "Rohit");

    cout << "==== TAXI MANAGEMENT SYSTEM ====\n";

    do {
        cout << "\n1. Book Ride";
        cout << "\n2. View All Rides";
        cout << "\n3. Combine Two Rides (+)";
        cout << "\n4. VIP Driver";
        cout << "\n5. Show Taxi Menu";
        cout << "\n6. Show Fare";
        cout << "\n7. Show Managers";
        cout << "\n8. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            r1.bookRide();
            break;

        case 2: {
            ifstream fin("ride.txt");
            if (!fin) {
                cout << "\n❌ No ride records found.\n";
                break;
            }
            string n, m, d, dest;
            long p;
            int t;
            cout << "\n Ride Records:\n";
            while (fin >> n >> p >> t >> m >> d >> dest)
                cout << "Driver: " << n << " | Phone: " << p
                     << " | Taxi No: " << t << " | Model: " << m
                     << " | Date: " << d << " | Destination: " << dest << endl;
            fin.close();
            Ride::showTotalRides();
            break;
        }

        case 3:
            cout << "\nEnter first ride:\n";
            r1.bookRide();
            cout << "\nEnter second ride:\n";
            r2.bookRide();
            r3 = r1 + r2;
            cout << "\nCombined Ride:\n";
            r3.showRide();
            break;

        case 4:
            vip.getDetails();
            vip.showDetails();
            break;

        case 5:
            menu.showMenu();
            break;

        case 6:
            showFare(fare);
            break;

        case 7:
            manager.showItems();
            break;

        case 8:
            cout << "\nThank you for using Taxi Management System!\n";
            break;

        case 9:
            createCodeFile();
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}
