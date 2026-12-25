#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <string>

using namespace std;

struct Room {
    int number;
    string type;
    double price;
    bool booked;
};

struct Booking {
    string guestName;
    string phone;
    int roomNumber;
    string checkInDate;
    int nights;
};

vector<Room> rooms;
vector<Booking> bookings;

const string ROOM_FILE = "rooms.txt";
const string BOOKING_FILE = "bookings.txt";

Room* findRoom(int number) {
    for (auto &r : rooms) {
        if (r.number == number)
            return &r;
    }
    return nullptr;
}

void saveRooms() {
    ofstream file(ROOM_FILE);
    for (auto &r : rooms) {
        file << r.number << "|" << r.type << "|" << r.price << "|" << r.booked << "\n";
    }
}

void saveBookings() {
    ofstream file(BOOKING_FILE);
    for (auto &b : bookings) {
        file << b.guestName << "|" << b.phone << "|" << b.roomNumber << "|"
             << b.checkInDate << "|" << b.nights << "\n";
    }
}

void loadRooms() {
    ifstream file(ROOM_FILE);
    if (!file) {
        rooms = {
            {101, "Single", 1200, false},
            {102, "Single", 1200, false},
            {201, "Double", 2000, false},
            {202, "Double", 2000, false},
            {301, "Deluxe", 3500, false}
        };
        saveRooms();
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string num, type, price, booked;
        if (getline(ss, num, '|') && getline(ss, type, '|') &&
            getline(ss, price, '|') && getline(ss, booked, '|')) {
            try {
                rooms.push_back({stoi(num), type, stod(price), stoi(booked) != 0});
            } catch (...) {
                cerr << "Invalid room data skipped.\n";
            }
        }
    }
}

void loadBookings() {
    ifstream file(BOOKING_FILE);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string name, phone, room, date, nights;
        if (getline(ss, name, '|') && getline(ss, phone, '|') &&
            getline(ss, room, '|') && getline(ss, date, '|') &&
            getline(ss, nights, '|')) {
            try {
                Booking b = {name, phone, stoi(room), date, stoi(nights)};
                bookings.push_back(b);
                Room* r = findRoom(b.roomNumber);
                if (r) r->booked = true;
            } catch (...) {
                cerr << "Invalid booking data skipped.\n";
            }
        }
    }
    saveRooms();
}

void showFreeRooms() {
    cout << "\n------ AVAILABLE ROOMS ------\n";
    for (auto &r : rooms) {
        if (!r.booked) {
            cout << "Room: " << r.number << " | Type: " << r.type
                 << " | Price: Rs." << r.price << " per night\n";
        }
    }
}

void bookRoom() {
    showFreeRooms();
    int number;
    cout << "\nEnter room number: ";
    cin >> number;
    cin.ignore(10000, '\n');

    Room* r = findRoom(number);
    if (!r) {
        cout << "Room not found!\n";
        return;
    }
    if (r->booked) {
        cout << "Room already booked!\n";
        return;
    }

    Booking b;
    b.roomNumber = number;
    cout << "Guest name: ";
    getline(cin, b.guestName);
    cout << "Phone number: ";
    getline(cin, b.phone);
    cout << "Check-in date (DD-MM-YYYY): ";
    getline(cin, b.checkInDate);
    cout << "Number of nights: ";
    cin >> b.nights;
    cin.ignore(10000, '\n');

    if (b.guestName.empty() || b.phone.empty() || b.checkInDate.empty() || b.nights <= 0) {
        cout << "Invalid booking details!\n";
        return;
    }

    bookings.push_back(b);
    r->booked = true;
    saveRooms();
    saveBookings();
    cout << "\nRoom booked successfully!\n";
}

void listBookings() {
    cout << "\n------ CURRENT BOOKINGS ------\n";
    if (bookings.empty()) {
        cout << "No current bookings.\n";
        return;
    }
    for (auto &b : bookings) {
        cout << "\nGuest: " << b.guestName << "\nPhone: " << b.phone
             << "\nRoom: " << b.roomNumber << "\nCheck-in: " << b.checkInDate
             << "\nNights: " << b.nights << "\n";
    }
}

void checkOut() {
    if (bookings.empty()) {
        cout << "No bookings available!\n";
        return;
    }
    listBookings();
    int number;
    cout << "\nEnter room number for checkout: ";
    cin >> number;
    cin.ignore(10000, '\n');

    for (int i = 0; i < (int)bookings.size(); i++) {
        if (bookings[i].roomNumber == number) {
            Room* r = findRoom(number);
            if (!r) {
                cout << "Room not found!\n";
                return;
            }
            double total = bookings[i].nights * r->price;
            cout << "\n================================\n";
            cout << "          HOTEL BILL\n";
            cout << "================================\n";
            cout << "Guest Name : " << bookings[i].guestName << "\n";
            cout << "Phone      : " << bookings[i].phone << "\n";
            cout << "Room       : " << number << "\n";
            cout << "Check-in   : " << bookings[i].checkInDate << "\n";
            cout << "Nights     : " << bookings[i].nights << "\n";
            cout << "Price/Night: Rs." << fixed << setprecision(2) << r->price << "\n";
            cout << "--------------------------------\n";
            cout << "TOTAL      : Rs." << total << "\n";
            cout << "================================\n";
            bookings.erase(bookings.begin() + i);
            r->booked = false;
            saveRooms();
            saveBookings();
            cout << "Checkout completed successfully!\n";
            return;
        }
    }
    cout << "No booking found for this room!\n";
}

int main() {
    loadRooms();
    loadBookings();
    int choice;
    do {
        cout << "\n================================\n";
        cout << "      HOTEL MANAGEMENT SYSTEM\n";
        cout << "================================\n";
        cout << "1. Show Free Rooms\n";
        cout << "2. Book a Room\n";
        cout << "3. Check Out and Print Bill\n";
        cout << "4. List Current Bookings\n";
        cout << "5. Exit\n";
        cout << "================================\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(10000, '\n');
        switch (choice) {
            case 1: showFreeRooms(); break;
            case 2: bookRoom(); break;
            case 3: checkOut(); break;
            case 4: listBookings(); break;
            case 5:
                saveRooms();
                saveBookings();
                cout << "Data saved. Thank you!\n";
                break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);
    return 0;
}
