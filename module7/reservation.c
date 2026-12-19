#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "reservation.h"

static GDBM_FILE db;


int open_database(const char *path) {
    db = gdbm_open(path, 0, GDBM_WRCREAT, 0600, NULL);

    if (!db)
        printf("Cannot open database.\n");

    return db != NULL;
}

void close_database(void) {
    gdbm_close(db);
}


int read_line(const char *prompt, char *buffer, int size) {
    char line[256];

    printf("%s", prompt);

    if (!fgets(line, sizeof(line), stdin))
        return 0;

    if (!strchr(line, '\n') && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        return 0;
    }

    line[strcspn(line, "\n")] = '\0';

    if (!line[0] || strlen(line) >= (size_t)size)
        return 0;

    strcpy(buffer, line);
    return 1;
}

int read_number(const char *prompt, int min, int max) {
    char input[64], *end;

    while (1) {
        if (read_line(prompt, input, sizeof(input))) {
            long n = strtol(input, &end, 10);

            if (end != input && !*end && n >= min && n <= max)
                return (int)n;
        }

        if (feof(stdin))
            return -1;

        printf("Invalid input.\n");
    }
}


static datum seat_key(Reservation *rec) {
    rec->id = rec->flight * ROWS * COLS
              + (rec->row - 1) * COLS + rec->col;

    datum key = {(char *)&rec->id, sizeof(rec->id)};
    return key;
}


static int load_reservation(Reservation *rec) {
    datum key = seat_key(rec);
    datum data = gdbm_fetch(db, key);

    if (!data.dptr)
        return 0;

    int valid = data.dsize == sizeof(*rec);

    if (valid)
        memcpy(rec, data.dptr, sizeof(*rec));

    free(data.dptr);
    return valid;
}


static int add_reservation(Reservation *rec) {
    datum key = seat_key(rec);
    datum data = {(char *)rec, sizeof(*rec)};

    return gdbm_store(db, key, data, GDBM_INSERT);
}


static int delete_reservation(Reservation *rec) {
    datum key = seat_key(rec);

    return gdbm_delete(db, key);
}


void list_reservations(void) {
    datum key = gdbm_firstkey(db);

    if (!key.dptr) {
        printf("No reservations.\n");
        return;
    }

    printf("Flight, Row, Column, Name\n");

    while (key.dptr) {
        datum data = gdbm_fetch(db, key);

        if (data.dptr && data.dsize == sizeof(Reservation)) {
            Reservation rec;
            memcpy(&rec, data.dptr, sizeof(rec));

            printf("%s, %d, %c, %s\n",
                   flights[rec.flight].code,
                   rec.row, 'A' + rec.col - 1, rec.name);
        }

        free(data.dptr);

        datum next = gdbm_nextkey(db, key);
        free(key.dptr);
        key = next;
    }
}


int seat_taken(int flight, int row, int col, int except_id) {
    Reservation rec = {.flight = flight, .row = row, .col = col};

    return load_reservation(&rec) && rec.id != except_id;
}

static int choose_seat(Reservation *rec) {
    rec->flight = select_flight();

    if (rec->flight < 0)
        return 0;

    show_seatmap(rec->flight);

    rec->row = read_number("Row: ", 1, ROWS);

    if (rec->row < 0)
        return 0;

    rec->col = read_number("Column: ", 1, COLS);

    return rec->col > 0;
}


void book_flight(void) {
    Reservation rec = {0};

    if (!choose_seat(&rec))
        return;

    if (seat_taken(rec.flight, rec.row, rec.col, -1)) {
        puts("Seat not available.");
        return;
    }

    if (!read_line("Passenger name: ", rec.name, sizeof(rec.name)))
        return;

    if (add_reservation(&rec) == 0)
        puts("Reserved.");
    else
        puts("Reservation failed.");
}


void update_reservation(void) {
    Reservation rec = {0};

    if (!choose_seat(&rec))
        return;

    if (!load_reservation(&rec)) {
        puts("Reservation not found.");
        return;
    }

    if (!read_line("New name: ", rec.name, sizeof(rec.name)))
        return;

    datum key = seat_key(&rec);
    datum data = {(char *)&rec, sizeof(rec)};

    if (gdbm_store(db, key, data, GDBM_REPLACE) == 0)
        puts("Reservation updated.");
    else
        puts("Update failed.");
}


void cancel_reservation(void) {
    Reservation rec = {0};

    if (!choose_seat(&rec))
        return;

    if (delete_reservation(&rec) == 0)
        puts("Seat released.");
    else
        puts("Reservation not found.");
}


void flight_report(void) {
    FILE *fp = fopen("flight_report.txt", "w");

    for (int i = 0; i < FLIGHT_COUNT; i++) {
        int open = available_seats(i);

        printf("%s | Booked: %d | Open: %d\n",
               flights[i].code, ROWS * COLS - open, open);

        if (fp)
            fprintf(fp, "%s | Booked: %d | Open: %d\n",
                    flights[i].code, ROWS * COLS - open, open);
    }

    if (fp)
        fclose(fp);
}