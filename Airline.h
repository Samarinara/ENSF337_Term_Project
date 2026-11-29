#ifndef AIRLINE_H
#define AIRLINE_H

#include <string>
#include <vector>
#include "Flight.h"

class Airline {
private:
    std::string name;
    std::vector<Flight> flights;

public:
    Airline(std::string airline_name);

    void displayFlights() const;
    Flight* findFlight(const std::string& flight_code);

    // Number of flights loaded, and access by list position (1-based,
    // matching the numbers shown to the user). Returns nullptr if out of range.
    int getFlightCount() const;
    Flight* getFlight(int number);

    // True if any flight already has a passenger with this id.
    // Passenger ids are unique across the whole airline.
    bool passengerIdExists(int passenger_id) const;

    // Loads flights and passengers. Passenger records that name an unknown
    // flight, a seat that does not exist or is taken, or an id already in
    // use are reported on std::cerr and skipped.
    bool loadData(const std::string& flight_file,
                  const std::string& passenger_file);

    bool savePassengerData(const std::string& passenger_file);
};

#endif
