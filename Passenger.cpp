#include "Passenger.h"
#include <iomanip>
#include <iostream>

Passenger::Passenger(int id, std::string first, std::string last,
                     std::string phone, int row, char seat)
    : passenger_id(id), first_name(first), last_name(last),
      phone_number(phone), seat_row(row), seat_letter(seat) {
}

int Passenger::getPassengerId() const {
    return passenger_id;
}

std::string Passenger::getFirstName() const {
    return first_name;
}

std::string Passenger::getLastName() const {
    return last_name;
}

std::string Passenger::getPhoneNumber() const {
    return phone_number;
}

int Passenger::getSeatRow() const {
    return seat_row;
}

char Passenger::getSeatLetter() const {
    return seat_letter;
}

// Prints one row of the passenger table. Column widths match the header
// printed by Flight::displayPassengers().
void Passenger::print() const {
    std::cout << std::left
              << std::setw(8)  << passenger_id
              << std::setw(13) << first_name
              << std::setw(13) << last_name
              << std::setw(16) << phone_number
              << std::right
              << std::setw(3)  << seat_row
              << std::setw(6)  << seat_letter
              << std::endl;
}
