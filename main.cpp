#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

class Violation {
public:
    int violationID;
    string driverName;
    string vehicleNumber;
    string violationType;
    double fineAmount;
    string paymentStatus;

    Violation() {}

    Violation(int id, string name, string vehicle, string type) {
        violationID = id;
        driverName = name;
        vehicleNumber = vehicle;
        violationType = type;
        fineAmount = calculateFine(type);
        paymentStatus = "Unpaid";
    }

    double calculateFine(string type) {
        if (type == "No Helmet")
            return 500;
        else if (type == "Signal Jump")
            return 1000;
        else if (type == "Overspeeding")
            return 1500;
        else if (type == "No Parking")
            return 300;
        else
            return 200; 
    }

    void display() {
        cout << "\nViolation ID    : " << violationID;
        cout << "\nDriver Name     : " << driverName;
        cout << "\nVehicle Number  : " << vehicleNumber;
        cout << "\nViolation Type  : " << violationType;
        cout << "\nFine Amount     : Rs. " << fineAmount;
        cout << "\nPayment Status  : " << paymentStatus << endl;
        cout << "-------------------------------\n";
    }
};

vector<Violation> violations;

void saveToFile() {
    ofstream file("traffic_records.txt");
    for (int i = 0; i < violations.size(); i++) {
        file << violations[i].violationID << "\n";
        file << violations[i].driverName << "\n";
        file << violations[i].vehicleNumber << "\n";
        file << violations[i].violationType << "\n";
        file << violations[i].fineAmount << "\n";
        file << violations[i].paymentStatus << "\n";
    }
    file.close();
}

void loadFromFile() {
    ifstream file("traffic_records.txt");
    if (!file)
        return;

    Violation v;
    while (file >> v.violationID) {
        file.ignore();
        getline(file, v.driverName);
        getline(file, v.vehicleNumber);
        getline(file, v.violationType);
        file >> v.fineAmount;
        file.ignore();
        getline(file, v.paymentStatus);
        violations.push_back(v);
    }
    file.close();
}

void addViolation() {
    int id;
    string name, vehicle, type;
    int choice;

    cout << "\nEnter Violation ID: ";
    cin >> id;
    cin.ignore();

    cout << "Enter Driver Name: ";
    getline(cin, name);

    cout << "Enter Vehicle Number: ";
    getline(cin, vehicle);

    cout << "\nSelect Violation Type:\n";
    cout << "1. No Helmet\n";
    cout << "2. Signal Jump\n";
    cout << "3. Overspeeding\n";
    cout << "4. No Parking\n";
    cout << "Enter choice: ";
    cin >> choice;
    cin.ignore();

    if (choice == 1)
        type = "No Helmet";
    else if (choice == 2)
        type = "Signal Jump";
    else if (choice == 3)
        type = "Overspeeding";
    else if (choice == 4)
        type = "No Parking";
    else
        type = "Other";

    Violation v(id, name, vehicle, type);
    violations.push_back(v);

    cout << "\nViolation record added successfully.\n";
    cout << "Fine Calculated: Rs. " << v.fineAmount << endl;

    saveToFile();
}

void viewAllViolations() {
    if (violations.empty()) {
        cout << "\nNo records found.\n";
        return;
    }

    cout << "\n--- All Traffic Violation Records ---\n";
    for (int i = 0; i < violations.size(); i++) {
        violations[i].display();
    }
}

void searchViolation() {
    int id;
    bool found = false;

    cout << "\nEnter Violation ID to search: ";
    cin >> id;

    for (int i = 0; i < violations.size(); i++) {
        if (violations[i].violationID == id) {
            cout << "\nRecord Found:\n";
            violations[i].display();
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nViolation record not found.\n";
    }
}

void updatePaymentStatus() {
    int id;
    bool found = false;

    cout << "\nEnter Violation ID to update payment status: ";
    cin >> id;

    for (int i = 0; i < violations.size(); i++) {
        if (violations[i].violationID == id) {
            found = true;
            cout << "\nCurrent Payment Status: " << violations[i].paymentStatus << endl;
            cout << "Mark as Paid? (1 for Yes / 0 for No): ";
            int choice;
            cin >> choice;

            if (choice == 1) {
                violations[i].paymentStatus = "Paid";
                cout << "\nPayment status updated successfully.\n";
                saveToFile();
            } else {
                cout << "\nPayment status unchanged.\n";
            }
            break;
        }
    }

    if (!found) {
        cout << "\nViolation record not found.\n";
    }
}

int main() {
    int choice;
    loadFromFile();

    do {
        cout << "\n===== Traffic Violation Management System =====\n";
        cout << "1. Add Violation Record\n";
        cout << "2. View All Violation Records\n";
        cout << "3. Search Violation Record\n";
        cout << "4. Update Payment Status\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addViolation();
                break;
            case 2:
                viewAllViolations();
                break;
            case 3:
                searchViolation();
                break;
            case 4:
                updatePaymentStatus();
                break;
            case 5:
                cout << "\nExiting program...\n";
                break;
            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}