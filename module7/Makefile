CFLAGS = -std=c11 -Wall -Wextra -I/opt/homebrew/include
LDLIBS = -L/opt/homebrew/lib -lgdbm

flight_reservation: main.c reservation.c seatmap.c reservation.h
	$(CC) $(CFLAGS) main.c reservation.c seatmap.c -o flight_reservation $(LDLIBS)

.PHONY: clean

clean:
	rm -f flight_reservation