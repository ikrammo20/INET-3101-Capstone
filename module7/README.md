# Airline Reservation System

## Problem Statement

This project is a small program that allows people to book, view, update, and cancel seat reservations for an airplane.
It is made in C and uses GDBM to save all the reservation information so it stays even after the program closes as it says in the rubric.

## Design and Architecture Details

### How It Works

When you run the program, it shows a menu with choices:

1. View flights
2. Show the seat map
3. Reserve a seat
4. Release a seat
5. List all reservations
6. Update a reservation
7. Flight report
0. Exit

You type the number for the action you want, and the program performs that action. It uses Flight and Reservation structs to store flight information, seat numbers, and passenger names.

The program has three different flights with 10 rows and 6 seats in each row. GDBM is used to store reservations and perform CRUD operations. The program also checks which seats are taken or empty before allowing someone to reserve a seat.

### Features

- View available flights.
- Show available and reserved seats.
- Make and cancel reservations.
- Update passenger names.
- List all saved reservations.
- Save information after the program closes.
- Prevent double bookings.
- Display flight reports.

## Files in This Project

- **main.c** - Main file with the menu.
- **seatmap.c** - Displays which seats are taken or empty.
- **reservation.c** - Saves, loads, updates, and deletes reservations.
- **reservation.h** - Contains structs and function declarations.
- **Makefile** - Compiles all the files together.
- **reservations_simple.gdbm** - Stores reservation information and is automatically created when the program runs.
- **flight_report.txt** - Created when the user generates a flight report.

The professor's GDBM starter code and an airline reservation system example were used as references for this project.

## CRUD Operations

- Create - Reserve a seat.
- Read - View all reservations.
- Update - Change the passenger name.
- Delete - Release a seat.

## Sample Test Cases

### Test Case 1: Reserve a Seat

1. Select option 3 (Reserve Seat).
2. Enter the following information:
   - Flight: FL101 - Minneapolis to New York
   - Row: 4
   - Column: 2 (B)
   - Passenger name: Siham Hassan
3. Expected: Seat 4B is successfully reserved.

### Test Case 2: View Reservations

1. Select option 5 (List Reservations).
2. Expected: The following reservation is displayed.

```text
Flight, Row, Column, Name
FL101, 4, B, Siham Hassan
```

### Test Case 3: Duplicate Booking

1. Select option 3.
2. Try to reserve seat 4B on flight FL101 again.
3. Expected: The program displays "Seat not available."

### Test Case 4: Update Reservation

1. Select option 6 (Update Reservation).
2. Select flight FL101, row 4, and column 2.
3. Change the passenger name from Siham Hassan to Amina Hassan.
4. Expected: The reservation is updated.

### Test Case 5: Data Persistence

1. Exit the program using option 0.
2. Restart the program.
3. Select option 5.
4. Expected: The updated reservation is still saved in the GDBM database.

### Test Case 6: Flight Report

1. Select option 7.
2. Expected: FL101 displays 1 booked seat and 59 open seats.

### Test Case 7: Release Seat

1. Select option 4.
2. Select flight FL101, row 4, and column 2.
3. Expected: The reservation is deleted and seat 4B becomes available again.

## Pros and Cons of Your Solution

**Pros:**

- Simple and easy to use.
- Saves data using GDBM.
- Has all basic reservation features.
- Prevents the same seat from being booked twice.
- Supports all four CRUD operations.

**Cons:**

- Only works in the terminal.
- No pictures or graphics.
- Only supports three flight routes.
- Does not have networking or waitlists.
- Updating only changes the passenger name.


## How to Run It

I built and ran this project in Visual Studio Code on my Mac. I used Homebrew to install GDBM.

To compile the program, enter the following command in the VS Code terminal:

```bash
make
```

To run the program:

```bash
./flight_reservation
```
## Demo Video Link

[Demo video](https://drive.google.com/file/d/1KIvY91FKmA5UlHABYgjP-sPMoCIpF345/view?usp=sharing)