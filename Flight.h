#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
#include <vector>
#include "Passenger.h"

class Flight {
private:
    std::string flight_code;
    std::string origin;
    std::string destination;
    int number_of_rows;
    int seats_per_row;
    std::vector<Passenger> passengers;

public:
    Flight(std::string code, std::string orig, std::string dest,
           int rows, int seats);

    void displaySeatMap() const;
    void displayPassengers() const;

    // True if the seat exists on this aircraft (rows start at 1,
    // seat letters start at 'A').
    bool isValidSeat(int row, char seat) const;
    // True if a passenger on this flight already holds the seat.
    bool isSeatTaken(int row, char seat) const;
    // Returns the passenger with this id, or nullptr if not on this flight.
    const Passenger* findPassenger(int passenger_id) const;

    // Adds the passenger if their seat exists, is free and their id is not
    // already on this flight. Returns false (and adds nothing) otherwise.
    bool addPassenger(const Passenger& passenger);
    // Removes the passenger with this id. Returns false if not found.
    bool removePassenger(int passenger_id);

    std::string getFlightCode() const;
    std::string getOrigin() const;
    std::string getDestination() const;
    int getNumberOfRows() const;
    int getSeatsPerRow() const;
    const std::vector<Passenger>& getPassengers() const;
};

#endif
