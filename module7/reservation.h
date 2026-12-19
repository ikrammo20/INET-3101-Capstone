#ifndef RESERVATION_H
#define RESERVATION_H

#include <gdbm.h>

#define ROWS 10
#define COLS 6
#define FLIGHT_COUNT 3
#define MAX_RESERVATIONS 500

typedef struct {
    char code[8];
    char route[64];
} Flight;

typedef struct {
    int id;
    int flight;
    int row;
    int col;
    char name[64];
} Reservation;

extern const Flight flights[FLIGHT_COUNT];


int open_database(const char *path);
void close_database(void);


void book_flight(void);
void list_reservations(void);
void update_reservation(void);
void cancel_reservation(void);


void view_flights(void);
void show_seatmap(int flight);
int available_seats(int flight);
int seat_taken(int flight, int row, int col, int except_id);
int select_flight(void);


int read_number(const char *prompt, int min, int max);
int read_line(const char *prompt, char *buffer, int size);
void flight_report(void);

#endif