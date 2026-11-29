#include "Flight.h"
#include <iomanip>
#include <iostream>

Flight::Flight(std::string code, std::string orig, std::string dest,
               int rows, int seats)
    : flight_code(code), origin(orig), destination(dest),
      number_of_rows(rows), seats_per_row(seats) {
}

void Flight::displaySeatMap() const {
    std::vector<std::vector<char>> seat_map(
        number_of_rows, std::vector<char>(seats_per_row, ' '));

    for (const Passenger& passenger : passengers) {
        if (isValidSeat(passenger.getSeatRow(), passenger.getSeatLetter())) {
            seat_map[passenger.getSeatRow() - 1]
                    [passenger.getSeatLetter() - 'A'] = 'X';
        }
    }

    std::string border = "    +";
    for (int seat = 0; seat < seats_per_row; seat++) {
        border += "---+";
    }

    std::cout << "Aircraft Seat Map for flight " << flight_code
              << " (" << origin << " to " << destination << ")\n\n";

    // Column letters.
    std::cout << "    ";
    for (int seat = 0; seat < seats_per_row; seat++) {
        std::cout << "  " << static_cast<char>('A' + seat) << " ";
    }
    std::cout << "\n" << border << "\n";

    for (int row = 0; row < number_of_rows; row++) {
        std::cout << std::setw(3) << row + 1 << " |";

        for (int seat = 0; seat < seats_per_row; seat++) {
            std::cout << " " << seat_map[row][seat] << " |";
        }

        std::cout << "\n" << border << "\n";
    }

    std::cout << "\nX = occupied seat\n";
}

void Flight::displayPassengers() const {
    const std::string line(61, '-');

    std::cout << "ID      First Name   Last Name    Phone           Row   Seat\n"
              << line << "\n";

    if (passengers.empty()) {
        std::cout << "(no passengers booked on this flight)\n";
    }

    for (const Passenger& passenger : passengers) {
        passenger.print();
    }

    std::cout << line << "\n";
}

bool Flight::isValidSeat(int row, char seat) const {
    return row >= 1 && row <= number_of_rows &&
           seat >= 'A' && seat < 'A' + seats_per_row;
}

bool Flight::isSeatTaken(int row, char seat) const {
    for (const Passenger& passenger : passengers) {
        if (passenger.getSeatRow() == row &&
            passenger.getSeatLetter() == seat) {
            return true;
        }
    }

    return false;
}

const Passenger* Flight::findPassenger(int passenger_id) const {
    for (const Passenger& passenger : passengers) {
        if (passenger.getPassengerId() == passenger_id) {
            return &passenger;
        }
    }

    return nullptr;
}

bool Flight::addPassenger(const Passenger& passenger) {
    int row = passenger.getSeatRow();
    char seat = passenger.getSeatLetter();

    if (!isValidSeat(row, seat) || isSeatTaken(row, seat) ||
        findPassenger(passenger.getPassengerId()) != nullptr) {
        return false;
    }

    passengers.push_back(passenger);
    return true;
}

bool Flight::removePassenger(int passenger_id) {
    for (auto it = passengers.begin(); it != passengers.end(); ++it) {
        if (it->getPassengerId() == passenger_id) {
            passengers.erase(it);
            return true;
        }
    }

    return false;
}

std::string Flight::getFlightCode() const {
    return flight_code;
}

std::string Flight::getOrigin() const {
    return origin;
}

std::string Flight::getDestination() const {
    return destination;
}

int Flight::getNumberOfRows() const {
    return number_of_rows;
}

int Flight::getSeatsPerRow() const {
    return seats_per_row;
}

const std::vector<Passenger>& Flight::getPassengers() const {
    return passengers;
}
