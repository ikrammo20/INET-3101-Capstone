#include <stdio.h>
#include "reservation.h"


const Flight flights[FLIGHT_COUNT] = {
    {"FL101", "Minneapolis to New York"},
    {"FL102", "Minneapolis to Chicago"},
    {"FL103", "Minneapolis to Los Angeles"}
};


int available_seats(int flight) {
    int count = 0;

    for (int r = 1; r <= ROWS; r++) {
        for (int c = 1; c <= COLS; c++) {
            if (!seat_taken(flight, r, c, -1)) {
                count++;
            }
        }
    }

    return count;
}


void view_flights(void) {
    for (int i = 0; i < FLIGHT_COUNT; i++) {
        printf("%d. %s - %s (%d seats open)\n",
               i + 1, flights[i].code,
               flights[i].route, available_seats(i));
    }
}


int select_flight(void) {
    view_flights();

    int choice = read_number("Select flight: ",
                             1, FLIGHT_COUNT);

    return choice < 0 ? -1 : choice - 1;
}


void show_seatmap(int flight) {
    printf("\nSeat Map for %s\n", flights[flight].code);
    printf("O = Open, X = Taken\n\n");
    printf("      A   B   C    D   E   F\n");

    for (int r = 1; r <= ROWS; r++) {
        printf("%2d   ", r);

        for (int c = 1; c <= COLS; c++) {
            if (c == 4) {
                printf("  ");
            }

            if (seat_taken(flight, r, c, -1)) {
                printf("[X] ");
            } else {
                printf("[O] ");
            }
        }

        printf("\n");
    }

    printf("Available seats: %d\n", available_seats(flight));
}