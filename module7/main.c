#include <stdio.h>
#include "reservation.h"

#define DATA_FILE "reservations_simple.gdbm"


void menu(void) {
    printf("\n--- Airline Reservation System ---\n");
    printf("1) View Flights\n");
    printf("2) Show Seatmap\n");
    printf("3) Reserve Seat\n");
    printf("4) Release Seat\n");
    printf("5) List Reservations\n");
    printf("6) Update Reservation\n");
    printf("7) Flight Report\n");
    printf("0) Exit\n");
}

int main(void) {
    int choice;

    if (!open_database(DATA_FILE))
        return 1;

    for (;;) {
        menu();
        choice = read_number("Choice: ", 0, 7);

        if (choice <= 0)
            break;

        if (choice == 1) {
            view_flights();

        } else if (choice == 2) {
            int flight = select_flight();

            if (flight >= 0)
                show_seatmap(flight);

        } else if (choice == 3) {
            book_flight();

        } else if (choice == 4) {
            cancel_reservation();

        } else if (choice == 5) {
            list_reservations();

        } else if (choice == 6) {
            update_reservation();

        } else if (choice == 7) {
            flight_report();
        }
    }

    close_database();

    return 0;
}