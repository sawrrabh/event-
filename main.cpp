#include <bits/stdc++.h>
using namespace std;

class User {
public:
    string name;
    string address;
    string phone;
    string date;
    float payment_advance = 0;
    int booking_id = 0;
};

class Event {
public:
    int time = 0;
    int guests = 0;
    int eventNumber = 0;
    string venue;
    bool booked = false;
    User user;
};

vector<Event> events;

// ------------------- ADD EVENT -------------------
void addEvent() {
    Event e;

    cout << "\nEnter Event Number: ";
    cin >> e.eventNumber;

    // Check duplicate
    for (auto &ev : events) {
        if (ev.eventNumber == e.eventNumber) {
            cout << "Event already exists!\n";
            return;
        }
    }

    cout << "Total Guests: ";
    cin >> e.guests;

    cout << "Total Time (minutes): ";
    cin >> e.time;

    cin.ignore();
    cout << "Venue Name: ";
    getline(cin, e.venue);

    events.push_back(e);

    cout << "✅ Event added successfully!\n";
}

// ------------------- SEARCH EVENT -------------------
void searchEvent() {
    int num;
    cout << "\nEnter Event Number: ";
    cin >> num;

    for (auto &e : events) {
        if (e.eventNumber == num) {
            cout << "\nEvent Found:\n";
            cout << "Guests: " << e.guests << endl;
            cout << "Time: " << e.time << endl;
            cout << "Venue: " << e.venue << endl;
            cout << (e.booked ? "Booked\n" : "Available\n");
            return;
        }
    }

    cout << "❌ Event not found\n";
}

// ------------------- BOOK EVENT -------------------
void bookEvent() {
    int num;
    cout << "\nEnter Event Number: ";
    cin >> num;

    for (auto &e : events) {
        if (e.eventNumber == num) {

            if (e.booked) {
                cout << "❌ Already booked\n";
                return;
            }

            cin.ignore();

            cout << "Booking ID: ";
            cin >> e.user.booking_id;
            cin.ignore();

            cout << "Name: ";
            getline(cin, e.user.name);

            cout << "City: ";
            getline(cin, e.user.address);

            cout << "Phone: ";
            getline(cin, e.user.phone);

            cout << "Date: ";
            getline(cin, e.user.date);

            cout << "Advance Payment: ";
            cin >> e.user.payment_advance;

            e.booked = true;

            cout << "✅ Booking successful!\n";
            return;
        }
    }

    cout << "❌ Event not found\n";
}

// ------------------- AVAILABLE EVENTS -------------------
void showAvailable() {
    bool found = false;

    for (auto &e : events) {
        if (!e.booked) {
            cout << "\nEvent No: " << e.eventNumber;
            cout << "\nVenue: " << e.venue << endl;
            found = true;
        }
    }

    if (!found) cout << "❌ No available events\n";
}

// ------------------- SEARCH USER -------------------
void searchUser() {
    string name;
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, name);

    for (auto &e : events) {
        if (e.booked && e.user.name == name) {
            cout << "\nFound Booking:\n";
            cout << "Event No: " << e.eventNumber << endl;
            cout << "Phone: " << e.user.phone << endl;
            return;
        }
    }

    cout << "❌ User not found\n";
}

// ------------------- BILLING -------------------
void checkout() {
    int num;
    cout << "\nEnter Event Number: ";
    cin >> num;

    for (auto &e : events) {
        if (e.eventNumber == num && e.booked) {

            int guests, time;
            cout << "Guests: ";
            cin >> guests;

            cout << "Time (minutes): ";
            cin >> time;

            int tables = ceil(guests / 6.0);
            int staff = ceil(guests / 10.0);

            double food = guests * 100;
            double staffCost = staff * (time / 60.0 * 30);
            double total = food + staffCost + 1500 + 1000;

            cout << "\n--- BILL ---\n";
            cout << "Tables: " << tables << endl;
            cout << "Staff: " << staff << endl;
            cout << "Total: " << total << endl;
            cout << "Advance Paid: " << e.user.payment_advance << endl;
            cout << "Remaining: " << total - e.user.payment_advance << endl;

            e.booked = false;
            return;
        }
    }

    cout << "❌ Event not found\n";
}

// ------------------- MAIN -------------------
int main() {
    int choice;

    do {
        cout << "\n===== EVENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Event\n";
        cout << "2. Search Event\n";
        cout << "3. Book Event\n";
        cout << "4. Available Events\n";
        cout << "5. Search User\n";
        cout << "6. Checkout\n";
        cout << "7. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addEvent(); break;
            case 2: searchEvent(); break;
            case 3: bookEvent(); break;
            case 4: showAvailable(); break;
            case 5: searchUser(); break;
            case 6: checkout(); break;
        }

    } while (choice != 7);

    return 0;
}
