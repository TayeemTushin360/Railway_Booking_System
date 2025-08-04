#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <ctime>
#include <string>
#include <cstdio>
#include <algorithm>

using namespace std;

void printColor(string text, string colorCode) {
    cout << colorCode << text << "\033[0m";
}

void printTitle(string text) {
    printColor(text, "\033[36m");
}

void printSuccess(string text) {
    printColor(text, "\033[32m");
}

void printError(string text) {
    printColor(text, "\033[31m");
}

void printPrompt(string text) {
    printColor(text, "\033[33m");
}

struct Train {
    int id;
    string name;
    string from;
    string to;
    string departure;
    string arrival;
    int availableSeats;
};


struct Passenger {
    string name;
    int age;
    string gender;
    string mobile;
};

vector<Train> trains;

void saveTrainsToFile(const vector<Train>& trains) {
    ofstream file("trains.txt");
    for (const Train& t : trains) {
        file << t.id << "|"
             << t.name << "|"
             << t.from << "|"
             << t.to << "|"
             << t.departure << "|"
             << t.arrival << "|"
             << t.availableSeats << "\n";
    }
    file.close();
}

vector<Train> loadTrainsFromFile() {
    vector<Train> loaded;
    ifstream file("trains.txt");

    if (!file) {
        loaded = {
            {101, "Suborno Express", "Dhaka", "Chittagong", "07:00 AM", "01:20 PM", 60},
            {202, "Parabat Express", "Dhaka", "Sylhet", "06:30 AM", "01:00 PM", 50},
            {303, "Silk City Express", "Dhaka", "Rajshahi", "02:45 PM", "09:00 PM", 55},
            {404, "Sundarban Express", "Dhaka", "Khulna", "08:15 PM", "06:20 AM", 40}
        };
        saveTrainsToFile(loaded);
        return loaded;
    }

    string line;
    while (getline(file, line)) {
        Train t;
        stringstream ss(line);
        string field;

        getline(ss, field, '|'); t.id = stoi(field);
        getline(ss, t.name, '|');
        getline(ss, t.from, '|');
        getline(ss, t.to, '|');
        getline(ss, t.departure, '|');
        getline(ss, t.arrival, '|');
        getline(ss, field, '|'); t.availableSeats = stoi(field);

        loaded.push_back(t);
    }
    file.close();
    return loaded;
}

int findTrainById(int id) {
    for (int i = 0; i < trains.size(); ++i) {
        if (trains[i].id == id)
            return i;
    }
    return -1;
}

void generateTicket(Passenger p, Train t) {
    string filename = p.name + "_ticket.txt";
    ofstream ticket(filename);

    time_t now = time(0);
    char* dt = ctime(&now);

    ticket << "================= Bangladesh Railway =================" << endl;
    ticket << "Date: " << dt;
    ticket << "------------------------------------------------------" << endl;
    ticket << "Passenger Name : " << p.name << endl;
    ticket << "Age            : " << p.age << endl;
    ticket << "Gender         : " << p.gender << endl;
    ticket << "Mobile         : " << p.mobile << endl;
    ticket << "------------------------------------------------------" << endl;
    ticket << "Train          : " << t.name << " (ID: " << t.id << ")" << endl;
    ticket << "Route          : " << t.from << " → " << t.to << endl;
    ticket << "Departure      : " << t.departure << endl;
    ticket << "Arrival        : " << t.arrival << endl;
    ticket << "Seat Number    : " << t.availableSeats + 1 << endl;
    ticket << "------------------------------------------------------" << endl;
    ticket << "       Please arrive 30 minutes before departure.     " << endl;
    ticket << "======================================================" << endl;
    ticket.close();

    ofstream history("history.txt", ios::app);
    history << p.name << "|" << p.age << "|" << p.gender << "|" << p.mobile << "|"
            << t.id << "|" << t.name << "|" << t.from << "|" << t.to << "|"
            << t.departure << "|" << t.arrival << "|" << t.availableSeats + 1 << "\n";
    history.close();

    printSuccess("\n✅ Ticket booked successfully!\n");
    printSuccess("🎟️ Ticket saved as: " + filename + "\n\n");
}

void bookTicket() {
    int selectedID;
    printPrompt("Enter Train ID to book: ");
    cin >> selectedID;

    int index = findTrainById(selectedID);
    if (index == -1) {
        printError("❌ Invalid Train ID.\n");
        return;
    }

    if (trains[index].availableSeats <= 0) {
        printError("❌ No seats available on this train.\n");
        return;
    }

    Passenger passenger;
    printPrompt("\n--- Fill Booking Form ---\n");
    printPrompt("Full Name   : ");
    cin.ignore();
    getline(cin, passenger.name);

    printPrompt("Age         : ");
    cin >> passenger.age;

    printPrompt("Gender (M/F): ");
    cin >> passenger.gender;

    printPrompt("Mobile No.  : ");
    cin >> passenger.mobile;

    trains[index].availableSeats--;
    saveTrainsToFile(trains);
    generateTicket(passenger, trains[index]);
}

void cancelBooking() {
    string name;
    printPrompt("Enter your name to cancel booking: ");
    cin.ignore();
    getline(cin, name);

    ifstream file("history.txt");
    ofstream temp("temp.txt");
    bool found = false;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string field, pname;
        getline(ss, pname, '|');

        if (pname == name) {
            for (int i = 0; i < 3; ++i) getline(ss, field, '|');
            getline(ss, field, '|');
            int trainID = stoi(field);
            int idx = findTrainById(trainID);
            if (idx != -1) trains[idx].availableSeats++;
            found = true;
            continue;
        }
        temp << line << "\n";
    }

    file.close();
    temp.close();

    remove("history.txt");
    rename("temp.txt", "history.txt");
    saveTrainsToFile(trains);

    if (found) {
        string filename = name + "_ticket.txt";
        remove(filename.c_str());
        printSuccess("✅ Booking cancelled and seat restored.\n");
    } else {
        printError("❌ Booking not found for name: " + name + "\n");
    }
}

void showBookingHistory() {
    ifstream history("history.txt");
    if (!history) {
        printError("\n❌ No booking history found.\n\n");
        return;
    }

    printTitle("\n=== Booking History ===\n\n");
    string line;
    while (getline(history, line)) {
        replace(line.begin(), line.end(), '|', ' ');
        cout << line << endl;
    }
    cout << endl;
    history.close();
}

bool adminLogin() {
    string username, password;
    printPrompt("\n--- Admin Login ---\n");
    printPrompt("Username: ");
    cin >> username;
    printPrompt("Password: ");
    cin >> password;

    if (username == "admin" && password == "1234") {
        printSuccess("✅ Login successful!\n\n");
        return true;
    } else {
        printError("❌ Incorrect credentials!\n");
        return false;
    }
}

void addTrain() {
    Train t;
    printPrompt("\n--- Add New Train ---\n");
    printPrompt("Train ID: "); cin >> t.id;
    cin.ignore();
    printPrompt("Name: "); getline(cin, t.name);
    printPrompt("From: "); getline(cin, t.from);
    printPrompt("To: "); getline(cin, t.to);
    printPrompt("Departure Time: "); getline(cin, t.departure);
    printPrompt("Arrival Time: "); getline(cin, t.arrival);
    printPrompt("Available Seats: "); cin >> t.availableSeats;

    trains.push_back(t);
    saveTrainsToFile(trains);
    printSuccess("✅ Train added successfully!\n");
}

void editTrain() {
    int id;
    printPrompt("\nEnter Train ID to edit: ");
    cin >> id;
    int idx = findTrainById(id);

    if (idx == -1) {
        printError("❌ Train not found.\n");
        return;
    }

    cin.ignore();
    printPrompt("New Name (current: " + trains[idx].name + "): ");
    getline(cin, trains[idx].name);
    printPrompt("New From: "); getline(cin, trains[idx].from);
    printPrompt("New To: "); getline(cin, trains[idx].to);
    printPrompt("New Departure: "); getline(cin, trains[idx].departure);
    printPrompt("New Arrival: "); getline(cin, trains[idx].arrival);
    printPrompt("New Seat Count: "); cin >> trains[idx].availableSeats;

    saveTrainsToFile(trains);
    printSuccess("✅ Train updated successfully!\n");
}

void deleteTrain() {
    int id;
    printPrompt("\nEnter Train ID to delete: ");
    cin >> id;
    int idx = findTrainById(id);

    if (idx == -1) {
        printError("❌ Train not found.\n");
        return;
    }

    trains.erase(trains.begin() + idx);
    saveTrainsToFile(trains);
    printSuccess("✅ Train deleted successfully!\n");
}

void adminPanel() {
    if (!adminLogin()) return;

    while (true) {
        printTitle("\n--- Admin Panel ---\n");
        printPrompt("[1] Add Train\n");
        printPrompt("[2] Edit Train\n");
        printPrompt("[3] Delete Train\n");
        printPrompt("[4] Back to Main Menu\n");
        printPrompt("Choose an option: ");
        int choice;
        cin >> choice;

        switch (choice) {
            case 1: addTrain(); break;
            case 2: editTrain(); break;
            case 3: deleteTrain(); break;
            case 4: return;
            default: printError("❌ Invalid choice.\n");
        }

        system("pause");
    }
}

void showTrainDashboard() {
    system("cls");
    printTitle("=== Bangladesh Railway Ticket Booking System ===\n\n");
    cout << left << setw(10) << "Train ID" << setw(25) << "Name" << setw(15)
         << "From" << setw(15) << "To" << setw(15) << "Departure" << setw(15)
         << "Arrival" << setw(10) << "Seats" << endl;
    cout << string(100, '-') << endl;

    for (auto &t : trains) {
        cout << setw(10) << t.id << setw(25) << t.name << setw(15)
             << t.from << setw(15) << t.to << setw(15) << t.departure
             << setw(15) << t.arrival << setw(10) << t.availableSeats << endl;
    }
    cout << endl;
}

void mainMenu() {
    while (true) {
        showTrainDashboard();

        printPrompt("[1] Book Ticket\n");
        printPrompt("[2] Exit\n");
        printPrompt("[3] View Booking History\n");
        printPrompt("[4] Cancel Booking\n");
        printPrompt("[5] Admin Panel\n");
        printPrompt("Choose an option: ");
        int choice;
        cin >> choice;

        switch (choice) {
            case 1: bookTicket(); break;
            case 2:
                printSuccess("\n🙏 Thank you for using Bangladesh Railway System.\n");
                return;
            case 3: showBookingHistory(); break;
            case 4: cancelBooking(); break;
            case 5: adminPanel(); break;
            default: printError("❌ Invalid choice. Try again.\n");
        }

        system("pause");
    }
}

int main() {
    system("");
    trains = loadTrainsFromFile();
    mainMenu();
    return 0;
}


