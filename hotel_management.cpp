
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstdint>
using namespace std;

// Customer Class
class Customer {
private:
    string name;
    string phone;

public:
    void getDetails() {
        cout << "Enter customer name: ";
        getline(cin, name);

        cout << "Enter phone number: ";
        getline(cin, phone);
    }

    string getName() {
        return name;
    }

    string getPhone() {
        return phone;
    }

    void setDetails(string n, string p) {
        name = n;
        phone = p;
    }
};

// Room Class
class Room {
private:
    int roomNumber;
    bool isBooked;
    Customer customer;

public:
    Room(int number = 0) {
        roomNumber = number;
        isBooked = false;
    }

    int getRoomNumber() {
        return roomNumber;
    }

    bool getStatus() {
        return isBooked;
    }

    void bookRoom(Customer c) {
        if (isBooked) {
            cout << "Room is already booked!\n";
            return;
        }

        customer = c;
        isBooked = true;
        cout << "Room booked successfully!\n";
    }

    void checkout() {
        if (!isBooked) {
            cout << "Room is already available!\n";
            return;
        }

        isBooked = false;
        customer.setDetails("", "");
        cout << "Checkout successful!\n";
    }

    void display() {
        cout << "\nRoom Number: " << roomNumber;
        cout << "\nStatus: "
             << (isBooked ? "Booked" : "Available");

        if (isBooked) {
            cout << "\nCustomer: " << customer.getName();
            cout << "\nPhone: " << customer.getPhone();
        }

        cout << "\n";
    }

    void saveText(ofstream &file) {
        file << roomNumber << "\n";
        file << isBooked << "\n";
        file << customer.getName() << "\n";
        file << customer.getPhone() << "\n";
    }

    void loadText(ifstream &file) {
        string number, status, name, phone;

        if (getline(file, number) &&
            getline(file, status) &&
            getline(file, name) &&
            getline(file, phone)) {

            roomNumber = stoi(number);
            isBooked = (status == "1");
            customer.setDetails(name, phone);
        }
    }

    void saveBinary(ofstream &file) {
        file.write(reinterpret_cast<char*>(&roomNumber),
                   sizeof(roomNumber));

        file.write(reinterpret_cast<char*>(&isBooked),
                   sizeof(isBooked));

        saveString(file, customer.getName());
        saveString(file, customer.getPhone());
    }

    void loadBinary(ifstream &file) {
        file.read(reinterpret_cast<char*>(&roomNumber),
                  sizeof(roomNumber));

        file.read(reinterpret_cast<char*>(&isBooked),
                  sizeof(isBooked));

        string name = loadString(file);
        string phone = loadString(file);

        customer.setDetails(name, phone);
    }

    static void saveString(ofstream &file, const string &value) {
        uint32_t length = static_cast<uint32_t>(value.size());
        file.write(reinterpret_cast<const char*>(&length),
                   sizeof(length));
        file.write(value.data(), length);
    }

    static string loadString(ifstream &file) {
        uint32_t length = 0;
        file.read(reinterpret_cast<char*>(&length), sizeof(length));

        if (!file || length > 10000) {
            file.setstate(ios::failbit);
            return "";
        }

        string value(length, '\0');

        if (length > 0) {
            file.read(&value[0], length);
        }

        return value;
    }
};

// Save records in text and binary files
void saveRecords(Room rooms[], int size) {
    ofstream textFile("hotel_records.txt");
    ofstream binaryFile("hotel_records.dat", ios::binary);

    if (!textFile || !binaryFile) {
        cout << "Error saving records!\n";
        return;
    }

    for (int i = 0; i < size; i++) {
        rooms[i].saveText(textFile);
        rooms[i].saveBinary(binaryFile);
    }

    cout << "Records saved successfully!\n";
}

// Load records when program starts
void loadRecords(Room rooms[], int size) {
    ifstream binaryFile("hotel_records.dat", ios::binary);

    if (binaryFile) {
        for (int i = 0; i < size; i++) {
            rooms[i].loadBinary(binaryFile);

            if (!binaryFile) {
                cout << "Binary records incomplete. Starting fresh.\n";
                return;
            }
        }

        cout << "Previous records loaded successfully!\n";
        return;
    }

    ifstream textFile("hotel_records.txt");

    if (textFile) {
        for (int i = 0; i < size; i++) {
            rooms[i].loadText(textFile);

            if (!textFile) {
                cout << "Text records incomplete. Starting fresh.\n";
                return;
            }
        }

        cout << "Previous records loaded successfully!\n";
    }
}

// Main Function
int main() {
    const int SIZE = 5;

    Room rooms[SIZE] = {
        Room(101), Room(102), Room(103),
        Room(104), Room(105)
    };

    loadRecords(rooms, SIZE);

    int choice, roomNumber;

    do {
        cout << "\n===== HOTEL MANAGEMENT SYSTEM =====\n";
        cout << "1. View Rooms\n";
        cout << "2. Book Room\n";
        cout << "3. Checkout\n";
        cout << "4. Search Room\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid number!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            for (int i = 0; i < SIZE; i++) {
                rooms[i].display();
            }
            break;

        case 2: {
            cout << "Enter room number: ";
            cin >> roomNumber;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            bool found = false;

            for (int i = 0; i < SIZE; i++) {
                if (rooms[i].getRoomNumber() == roomNumber) {
                    found = true;

                    if (rooms[i].getStatus()) {
                        cout << "Room is already booked!\n";
                    } else {
                        Customer c;
                        c.getDetails();
                        rooms[i].bookRoom(c);
                        saveRecords(rooms, SIZE);
                    }

                    break;
                }
            }

            if (!found) {
                cout << "Room not found!\n";
            }
            break;
        }

        case 3: {
            cout << "Enter room number: ";
            cin >> roomNumber;

            bool found = false;

            for (int i = 0; i < SIZE; i++) {
                if (rooms[i].getRoomNumber() == roomNumber) {
                    found = true;
                    rooms[i].checkout();
                    saveRecords(rooms, SIZE);
                    break;
                }
            }

            if (!found) {
                cout << "Room not found!\n";
            }
            break;
        }

        case 4: {
            cout << "Enter room number: ";
            cin >> roomNumber;

            bool found = false;

            for (int i = 0; i < SIZE; i++) {
                if (rooms[i].getRoomNumber() == roomNumber) {
                    rooms[i].display();
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Room not found!\n";
            }
            break;
        }

        case 5:
            cout << "Thank you for using the system!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
