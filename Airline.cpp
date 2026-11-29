#include "Airline.h"
#include "FileRecordIO.h"
#include <iomanip>
#include <iostream>

Airline::Airline(std::string airline_name)
    : name(airline_name) {
}

bool Airline::loadData(const std::string& flight_file,
                       const std::string& passenger_file) {

    std::vector<FlightRecord> flight_records;
    std::string error_message;

    if (!readFlightRecords(flight_file, flight_records, error_message)) {
        std::cerr << error_message << std::endl;
        return false;
    }

    flights.clear();

    for (const FlightRecord& record : flight_records) {
        if (record.number_of_rows < 1 || record.seats_per_row < 1 ||
            record.seats_per_row > 26) {
            std::cerr << "Warning: skipping flight " << record.flight_code
                      << " in " << flight_file
                      << " (invalid rows or seats per row).\n";
            continue;
        }

        if (findFlight(record.flight_code) != nullptr) {
            std::cerr << "Warning: skipping duplicate flight "
                      << record.flight_code << " in " << flight_file << ".\n";
            continue;
        }

        flights.push_back(
            Flight(record.flight_code,
                   record.origin,
                   record.destination,
                   record.number_of_rows,
                   record.seats_per_row)
        );
    }

    std::vector<PassengerRecord> passenger_records;

    if (!readPassengerRecords(passenger_file,
                              passenger_records,
                              error_message)) {
        std::cerr << error_message << std::endl;
        return false;
    }

    for (const PassengerRecord& record : passenger_records) {
        Flight* flight = findFlight(record.flight_code);
        const char* problem = nullptr;

        if (flight == nullptr) {
            problem = "unknown flight";
        } else if (!flight->isValidSeat(record.seat_row, record.seat_letter)) {
            problem = "seat does not exist on this flight";
        } else if (flight->isSeatTaken(record.seat_row, record.seat_letter)) {
            problem = "seat is already taken";
        } else if (passengerIdExists(record.passenger_id)) {
            problem = "passenger id is already in use";
        }

        if (problem != nullptr) {
            std::cerr << "Warning: skipping passenger " << record.passenger_id
                      << " (" << record.first_name << " " << record.last_name
                      << ", flight " << record.flight_code << ", seat "
                      << record.seat_row << record.seat_letter << ") in "
                      << passenger_file << ": " << problem << ".\n";
            continue;
        }

        flight->addPassenger(
            Passenger(record.passenger_id,
                      record.first_name,
                      record.last_name,
                      record.phone_number,
                      record.seat_row,
                      record.seat_letter)
        );
    }

    return true;
}

void Airline::displayFlights() const {
    std::cout << "Here is the list of available flights:\n\n"
              << std::left
              << "    " << std::setw(8) << "Flight"
              << std::setw(12) << "From"
              << std::setw(12) << "To"
              << std::setw(6) << "Rows"
              << "Seats/Row\n"
              << "    " << std::string(46, '-') << "\n";

    int number = 1;
    for (const Flight& flight : flights) {
        std::cout << std::right << std::setw(2) << number++ << ". "
                  << std::left
                  << std::setw(8) << flight.getFlightCode()
                  << std::setw(12) << flight.getOrigin()
                  << std::setw(12) << flight.getDestination()
                  << std::setw(6) << flight.getNumberOfRows()
                  << flight.getSeatsPerRow() << "\n";
    }

    std::cout << std::right;
}

Flight* Airline::findFlight(const std::string& flight_code) {
    for (Flight& flight : flights) {
        if (flight.getFlightCode() == flight_code) {
            return &flight;
        }
    }

    return nullptr;
}

int Airline::getFlightCount() const {
    return static_cast<int>(flights.size());
}

bool Airline::passengerIdExists(int passenger_id) const {
    for (const Flight& flight : flights) {
        if (flight.findPassenger(passenger_id) != nullptr) {
            return true;
        }
    }

    return false;
}

Flight* Airline::getFlight(int number) {
    if (number < 1 || number > getFlightCount()) {
        return nullptr;
    }

    return &flights[number - 1];
}

bool Airline::savePassengerData(const std::string& passenger_file) {
    std::vector<PassengerRecord> passenger_records;
    std::string error_message;

    for (const Flight& flight : flights) {
        for (const Passenger& passenger : flight.getPassengers()) {
            PassengerRecord record;

            record.flight_code = flight.getFlightCode();
            record.passenger_id = passenger.getPassengerId();
            record.first_name = passenger.getFirstName();
            record.last_name = passenger.getLastName();
            record.phone_number = passenger.getPhoneNumber();
            record.seat_row = passenger.getSeatRow();
            record.seat_letter = passenger.getSeatLetter();

            passenger_records.push_back(record);
        }
    }

    if (!writePassengerRecords(passenger_file,
                               passenger_records,
                               error_message)) {
        std::cerr << error_message << std::endl;
        return false;
    }

    return true;
}
