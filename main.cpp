// main.cpp
// Frontend for the Flight Management Application System (FMAS).
// Handles the title screen, menus and user input. All flight and
// passenger data is managed by the Airline, Flight and Passenger classes.

#include <cctype>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include "Airline.h"

using namespace std;

// Default data files. A different pair can be given on the command line:
//     ./project flights_test2.txt passengers_test2.txt
const string DEFAULT_FLIGHT_FILE = "flights.txt";
const string DEFAULT_PASSENGER_FILE = "passengers.txt";

// ---------- Input helpers ----------

// Waits for the user to press Return.
void pressReturn() {
    cout << "<<< Press Return to Continue>>>>";
    string line;
    getline(cin, line);
}

// Prompts until the user enters a whole number. Discards the rest of the line.
int readInt(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        if (cin.eof())   // input ended (e.g. Ctrl+D), stop instead of looping
            exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

// Prompts for a single word (no spaces). Discards the rest of the line.
string readWord(const string& prompt) {
    string word;
    cout << prompt;
    if (!(cin >> word))   // input ended (e.g. Ctrl+D)
        exit(0);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return word;
}

// ---------- Screens ----------

// Title screen shown when the program starts.
void displayTitle() {
    cout << "Version: 1.0"
         << "\nTerm Project - Flight Management Program in C++"
         << "\nProduced by: Sam Katevatis, Mahmood Muntasir and Elijah Black Kettle"
         << "\nYear: 2026\n\n";
    pressReturn();
}

// Prints the main menu and returns the user's choice.
int showMenu() {
    cout << "\nPlease select one of the following options:\n"
         << "\n   1. Display all flights."
         << "\n   2. Select a flight."
         << "\n   3. Display Flight Seat Map."
         << "\n   4. Display Passengers Information."
         << "\n   5. Add a New Passenger."
         << "\n   6. Remove an Existing Passenger."
         << "\n   7. Save data."
         << "\n   8. Quit.\n\n";
    return readInt("Enter your choice: (1, 2, 3, 4, 5, 6, 7, or 8) ");
}

// ---------- Menu actions ----------

// Option 2: asks for a flight by its list number and returns it,
// or nullptr if the number is not valid.
Flight* selectFlight(Airline& airline) {
    int number = readInt("Enter the flight number: ");
    Flight* flight = airline.getFlight(number);

    if (flight == nullptr)
        cout << "Invalid flight number. Please enter a number from 1 to "
             << airline.getFlightCount() << ".\n";
    else
        cout << "You have selected flight " << flight->getFlightCode()
             << " from " << flight->getOrigin()
             << " to " << flight->getDestination() << ".\n";
    return flight;
}

// Option 4: prints the passenger table for a flight.
void showPassengers(const Flight& flight) {
    cout << "Passenger List (Flight: " << flight.getFlightCode()
         << " from " << flight.getOrigin()
         << " to " << flight.getDestination() << ")\n\n";
    flight.displayPassengers();
}

// Option 5: reads a new passenger's details and adds them to the flight.
// Each value is checked as soon as it is entered, so the user is not asked
// for the rest of the details when an earlier one is already invalid.
void addPassenger(Airline& airline, Flight& flight) {
    int id = readInt("Please enter the passenger id: ");
    if (id <= 0) {
        cout << "Passenger id must be a positive number.\n";
        return;
    }
    if (airline.passengerIdExists(id)) {
        cout << "Passenger id " << id << " is already in use.\n";
        return;
    }

    string first = readWord("Please enter the passenger first name: ");
    string last = readWord("Please enter the passenger last name: ");
    string phone = readWord("Please enter the passenger phone number: ");
    int row = readInt("Enter the passenger's desired row: ");
    char seat = toupper(readWord("Enter the passenger's desired seat: ")[0]);

    if (!flight.isValidSeat(row, seat)) {
        char last_seat = 'A' + flight.getSeatsPerRow() - 1;
        cout << "Seat " << row << seat << " does not exist on this flight "
             << "(rows 1-" << flight.getNumberOfRows()
             << ", seats A-" << last_seat << ").\n";
        return;
    }
    if (flight.isSeatTaken(row, seat)) {
        cout << "Seat " << row << seat << " is already taken.\n";
        return;
    }

    if (flight.addPassenger(Passenger(id, first, last, phone, row, seat)))
        cout << "Passenger " << first << " " << last << " was added to flight "
             << flight.getFlightCode() << ".\n";
    else
        cout << "Passenger could not be added.\n";
}

// Option 6: removes a passenger from the flight by id.
void removePassenger(Flight& flight) {
    int id = readInt("Please enter the id of the passenger that needs to be removed: ");

    const Passenger* p = flight.findPassenger(id);
    if (p == nullptr) {
        cout << "\nNo passenger with id " << id << " is on this flight.\n";
        return;
    }

    // Copy the name before removing, since p is erased with it.
    string name = p->getFirstName() + " " + p->getLastName();
    flight.removePassenger(id);
    cout << "\nPassenger " << name << " was successfully removed from flight "
         << flight.getFlightCode() << ".\n";
}

// Option 7: asks for confirmation, then saves all passengers to the file.
void saveData(Airline& airline, const string& passenger_file) {
    string answer = readWord("Save the updated passenger data to " + passenger_file + "? (Y or N) ");

    if (toupper(answer[0]) != 'Y')
        cout << "\nData was not saved.\n";
    else if (airline.savePassengerData(passenger_file))
        cout << "\nAll passenger data was saved successfully.\n";
    else
        cout << "\nPassenger data could not be saved.\n";
}

// ---------- Main ----------

int main(int argc, char* argv[]) {
    string flight_file = DEFAULT_FLIGHT_FILE;
    string passenger_file = DEFAULT_PASSENGER_FILE;

    if (argc == 3) {
        flight_file = argv[1];
        passenger_file = argv[2];
    } else if (argc != 1) {
        cerr << "Usage: " << argv[0] << " [flight_file passenger_file]\n";
        return 1;
    }

    displayTitle();

    // Load all flights and passengers from the data files.
    Airline airline("FMAS");
    if (!airline.loadData(flight_file, passenger_file)) {
        cout << "Unable to load data. Program terminated.\n";
        return 1;
    }

    Flight* selected = nullptr;   // currently selected flight (none at start)
    int choice = 0;

    while (choice != 8) {
        choice = showMenu();
        cout << endl;

        switch (choice) {
            case 1:
                airline.displayFlights();
                cout << endl;
                pressReturn();
                break;
            case 2: {
                // Keep the previous selection if the number is invalid.
                Flight* found = selectFlight(airline);
                if (found != nullptr)
                    selected = found;
                cout << endl;
                pressReturn();
                break;
            }
            case 3:
            case 4:
            case 5:
            case 6:
                // Options 3 to 6 all need a selected flight.
                if (selected == nullptr) {
                    cout << "Please select a flight first (option 2).\n";
                } else if (choice == 3) {
                    selected->displaySeatMap();
                    cout << endl;
                } else if (choice == 4) {
                    showPassengers(*selected);
                } else if (choice == 5) {
                    // As in the sample run, the menu comes straight back
                    // after adding, without a "Press Return" pause.
                    addPassenger(airline, *selected);
                    break;
                } else {
                    removePassenger(*selected);
                }
                pressReturn();
                break;
            case 7:
                saveData(airline, passenger_file);
                pressReturn();
                break;
            case 8:
                cout << "Program terminated.\n";
                break;
            default:
                cout << "Invalid choice. Please enter a number from 1 to 8.\n\n";
                pressReturn();
        }
    }

    return 0;
}
