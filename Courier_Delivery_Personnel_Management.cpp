#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
using namespace std;

// Base class: common details shared by people in the courier system.
class Person {
protected:
    int id;
    string name, phone;
public:
    Person(int i, string n, string p) : id(i), name(n), phone(p) {}
    virtual void display() const = 0;
    int getId() const { return id; }
    string getName() const { return name; }
    virtual ~Person() = default;
};

// Inheritance: DeliveryPersonnel reuses the common Person attributes.
class DeliveryPersonnel : public Person {
    string vehicleNo;
    bool available;
public:
    DeliveryPersonnel(int i, string n, string p, string v)
        : Person(i, n, p), vehicleNo(v), available(true) {}
    void display() const override {
        cout << left << setw(6) << id << setw(20) << name
             << setw(16) << phone << setw(14) << vehicleNo
             << (available ? "Available" : "Busy") << '\n';
    }
    bool isAvailable() const { return available; }
    void setAvailable(bool value) { available = value; }
};

// Parcel is a domain object containing shipment information.
class Parcel {
    int parcelId;
    string sender, receiver, destination, status;
    double weight;
public:
    Parcel(int id, string s, string r, string d, double w)
        : parcelId(id), sender(s), receiver(r), destination(d),
          status("Booked"), weight(w) {}
    int getId() const { return parcelId; }
    string getDestination() const { return destination; }
    string getStatus() const { return status; }
    void updateStatus(const string& s) { status = s; }
    void display() const {
        cout << left << setw(8) << parcelId << setw(17) << sender
             << setw(17) << receiver << setw(20) << destination
             << setw(9) << fixed << setprecision(1) << weight
             << status << '\n';
    }
};

// Customer records are maintained independently of delivery assignments.
class Customer {
    int customerId;
    string name, phone, address;
public:
    Customer(int i, string n, string p, string a)
        : customerId(i), name(n), phone(p), address(a) {}
    int getId() const { return customerId; }
    void display() const {
        cout << customerId << " | " << name << " | " << phone
             << " | " << address << '\n';
    }
};

// Composition: each assignment owns its Parcel object by value.
// Aggregation: personnel is associated through personnelId; the personnel
// object is stored independently in the management system.
class DeliveryAssignment {
    int assignmentId;
    Parcel parcel;
    int personnelId;
    string assignedDate;
public:
    DeliveryAssignment(int a, const Parcel& p, int staff, string date)
        : assignmentId(a), parcel(p), personnelId(staff), assignedDate(date) {}
    int getId() const { return assignmentId; }
    int getParcelId() const { return parcel.getId(); }
    int getPersonnelId() const { return personnelId; }
    void updateStatus(const string& s) { parcel.updateStatus(s); }
    void display() const {
        cout << "Assignment: " << assignmentId
             << " | Parcel: " << parcel.getId()
             << " | Personnel ID: " << personnelId
             << " | Date: " << assignedDate
             << " | Status: " << parcel.getStatus() << '\n';
    }
};

class CourierManagementSystem {
    vector<DeliveryPersonnel> staff;
    vector<Customer> customers;
    vector<DeliveryAssignment> assignments;
    int nextAssignmentId = 1;
public:
    void addPersonnel() {
        int id; string name, phone, vehicle;
        cout << "Personnel ID: "; cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Name: "; getline(cin, name);
        cout << "Phone: "; getline(cin, phone);
        cout << "Vehicle number: "; getline(cin, vehicle);
        staff.emplace_back(id, name, phone, vehicle);
        cout << "Personnel added successfully.\n";
    }
    void listPersonnel() const {
        cout << "\nID    Name                Phone           Vehicle       Status\n";
        for (const auto& p : staff) p.display();
        if (staff.empty()) cout << "No personnel records.\n";
    }
    void addCustomer() {
        int id; string name, phone, address;
        cout << "Customer ID: "; cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Name: "; getline(cin, name);
        cout << "Phone: "; getline(cin, phone);
        cout << "Address: "; getline(cin, address);
        customers.emplace_back(id, name, phone, address);
        cout << "Customer added successfully.\n";
    }
    void bookAndAssignParcel() {
        int pid, staffId; string sender, receiver, destination, date;
        double weight;
        cout << "Parcel ID: "; cin >> pid;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Sender: "; getline(cin, sender);
        cout << "Receiver: "; getline(cin, receiver);
        cout << "Destination: "; getline(cin, destination);
        cout << "Weight (kg): "; cin >> weight;
        cout << "Available personnel IDs: ";
        bool found = false;
        for (const auto& p : staff)
            if (p.isAvailable()) { cout << p.getId() << " "; found = true; }
        if (!found) { cout << "\nNo available personnel.\n"; return; }
        cout << "\nAssign to personnel ID: "; cin >> staffId;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Assignment date (DD-MM-YYYY): "; getline(cin, date);
        auto it = find_if(staff.begin(), staff.end(), [&](const auto& p) {
            return p.getId() == staffId && p.isAvailable();
        });
        if (it == staff.end()) {
            cout << "Invalid or unavailable personnel ID.\n"; return;
        }
        Parcel parcel(pid, sender, receiver, destination, weight);
        assignments.emplace_back(nextAssignmentId++, parcel, staffId, date);
        it->setAvailable(false);
        cout << "Parcel booked and assigned successfully.\n";
    }
    void listAssignments() const {
        cout << "\n--- DELIVERY ASSIGNMENTS ---\n";
        for (const auto& a : assignments) a.display();
        if (assignments.empty()) cout << "No assignments found.\n";
    }
    void updateDeliveryStatus() {
        int aid, choice;
        cout << "Assignment ID: "; cin >> aid;
        auto it = find_if(assignments.begin(), assignments.end(),
            [&](const auto& a) { return a.getId() == aid; });
        if (it == assignments.end()) { cout << "Assignment not found.\n"; return; }
        cout << "1. Picked Up  2. In Transit  3. Delivered\nChoice: ";
        cin >> choice;
        if (choice == 1) it->updateStatus("Picked Up");
        else if (choice == 2) it->updateStatus("In Transit");
        else if (choice == 3) {
            it->updateStatus("Delivered");
            for (auto& p : staff)
                if (p.getId() == it->getPersonnelId()) p.setAvailable(true);
        } else { cout << "Invalid status choice.\n"; return; }
        cout << "Delivery status updated.\n";
    }
    void listCustomers() const {
        cout << "\n--- CUSTOMERS ---\n";
        for (const auto& c : customers) c.display();
        if (customers.empty()) cout << "No customer records.\n";
    }
    void run() {
        int choice;
        do {
            cout << "\n===== COURIER DELIVERY PERSONNEL MANAGEMENT =====\n"
                 << "1. Add delivery personnel\n2. View personnel\n"
                 << "3. Add customer\n4. Book and assign parcel\n"
                 << "5. View assignments\n6. Update delivery status\n"
                 << "7. View customers\n0. Exit\nEnter choice: ";
            if (!(cin >> choice)) break;
            switch (choice) {
                case 1: addPersonnel(); break;
                case 2: listPersonnel(); break;
                case 3: addCustomer(); break;
                case 4: bookAndAssignParcel(); break;
                case 5: listAssignments(); break;
                case 6: updateDeliveryStatus(); break;
                case 7: listCustomers(); break;
                case 0: cout << "Thank you. System closed.\n"; break;
                default: cout << "Invalid menu option. Try again.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    CourierManagementSystem system;
    system.run();
    return 0;
}
