# ENSF337_Term_Project

Flight Management Application System (FMAS), a console C++ program for
viewing flights, seat maps and passengers, adding and removing passengers,
and saving the changes back to file.

By Sam Katevatis, Mahmood Muntasir and Elijah Black Kettle (2026).

## Build and run

```sh
make                                              # builds ./project
./project                                         # uses flights.txt / passengers.txt
./project flights_test2.txt passengers_test2.txt  # second data set
```

Without `make`: `g++ -std=c++17 -Wall -o project *.cpp`

## Menu

1. Display all flights (numbered, with rows and seats per row)
2. Select a flight by its number from option 1
3. Display the selected flight's seat map (`-` = available, `X` = occupied)
4. Display the selected flight's passengers
5. Add a new passenger to the selected flight
6. Remove a passenger from the selected flight by id
7. Save all passenger data back to the passenger file
8. Quit

## Data files

Fields are whitespace-separated, one record per line.

| File | Format |
|---|---|
| flights | `code origin destination rows seats_per_row` |
| passengers | `flight_code id first last phone row seat_letter` |

Rows are numbered from 1 and seat letters start at `A`.

## Validation

- **Adding a passenger:** the id must be positive and not already used on
  any flight, and the seat must exist on the aircraft and be free.
- **Loading:** a passenger record with an unknown flight, a seat that does
  not exist, a seat that is already taken, or an id already in use is
  reported on stderr and skipped. `passengers_test2.txt` contains one such
  record on purpose (35003, seat 1D on 3-seat-per-row flight BB425). Saving
  writes only the passengers that loaded.

## Code layout

| File | Role |
|---|---|
| `main.cpp` | Title screen, menu loop, input handling |
| `Airline` | Owns all flights, loads and saves data |
| `Flight` | Seats, passenger list, seat map and validation |
| `Passenger` | One passenger's details |
| `FileRecordIO` | Reads and writes the raw text records |
