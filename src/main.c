#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUMBER_OF_MOVIES 3
#define SEAT_ROWS 5
#define SEAT_COLUMNS 5

struct Movie {
    char name[100];
    bool seat[SEAT_ROWS][SEAT_COLUMNS]; // true = free, false = booked
} movies[NUMBER_OF_MOVIES];

void setMovieNameAndSeat(void);
void displayMovieName(void);
void displaySeat(int movieIndex);
void buyATicket(void);
void ticketBooking(int movieIndex, int row, int column);

bool isHouseFull(int movieIndex);
bool readSeat(int movieIndex, int *row, int *column);
void readLine(const char *prompt, char *text, int size);
void readRequired(const char *prompt, char *text, int size);
int readNumber(const char *prompt);

int main(void) {
    setMovieNameAndSeat();

    while (1) {
        int choice = readNumber("\n"
                                "=====Movie Ticket Booking System=====\n"
                                " 1. Show All Movies.\n"
                                " 2. Buy a Ticket.\n"
                                " 3. Exit.\n"
                                "\n"
                                "Enter Your Choice: ");

        if (choice == 1) {
            displayMovieName();
        } else if (choice == 2) {
            buyATicket();
        } else if (choice == 3) {
            break;
        } else {
            printf("\nEnter a Valid Choice.\n");
        }
    }

    return 0;
}

void setMovieNameAndSeat(void) {
    strcpy(movies[0].name, "Avengers: Infinity War");
    strcpy(movies[1].name, "Captain Marvel");
    strcpy(movies[2].name, "Spider-Man: Homecoming");

    for (int i = 0; i < NUMBER_OF_MOVIES; i++)
        for (int j = 0; j < SEAT_ROWS; j++)
            for (int k = 0; k < SEAT_COLUMNS; k++)
                movies[i].seat[j][k] = true;
}

void displayMovieName(void) {
    printf("\n");

    for (int i = 0; i < NUMBER_OF_MOVIES; i++)
        printf("Movie Number %d: %s\n", i + 1, movies[i].name);
}

void displaySeat(int movieIndex) {
    printf("\n%s\n\n", movies[movieIndex].name);

    for (int j = 0; j < SEAT_ROWS; j++) {
        for (int k = 0; k < SEAT_COLUMNS; k++) {
            if (movies[movieIndex].seat[j][k])
                printf("%c%d ", 'A' + k, j + 1);
            else
                printf("XX ");
        }

        printf("\n");
    }

    printf("\n");
}

void buyATicket(void) {
    displayMovieName();

    int movieIndex = readNumber("\nEnter Movie Number: ") - 1;

    if (movieIndex < 0 || movieIndex >= NUMBER_OF_MOVIES) {
        printf("\nThis Movie Does Not Exist.\n");
        return;
    }

    displaySeat(movieIndex);

    if (isHouseFull(movieIndex)) {
        printf("Sorry, All the Seats are Booked.\n");
        return;
    }

    int row, column;

    while (!readSeat(movieIndex, &row, &column))
        ;

    ticketBooking(movieIndex, row, column);
}

void ticketBooking(int movieIndex, int row, int column) {
    char name[100];
    char phoneNumber[20];

    readRequired("\nEnter Your Name: ", name, sizeof(name));
    readRequired("Enter Your Phone Number: ", phoneNumber, sizeof(phoneNumber));

    movies[movieIndex].seat[row][column] = false;

    printf("\n"
           "=============================================\n"
           " Name:          %s\n"
           " Phone Number:  %s\n"
           " Movie Name:    %s\n"
           " Seat Number:   %c%d\n"
           "=============================================\n",
           name, phoneNumber, movies[movieIndex].name, 'A' + column, row + 1);
}

bool isHouseFull(int movieIndex) {
    for (int j = 0; j < SEAT_ROWS; j++)
        for (int k = 0; k < SEAT_COLUMNS; k++)
            if (movies[movieIndex].seat[j][k])
                return false;

    return true;
}

// Turns a seat like B3 into a row and a column. Returns false if it can not be booked.
bool readSeat(int movieIndex, int *row, int *column) {
    char seat[10];
    readLine("Enter Seat Number (\"XX\" = Booked): ", seat, sizeof(seat));

    *column = toupper((unsigned char) seat[0]) - 'A';
    *row = seat[0] == '\0' ? -1 : seat[1] - '1';

    if (strlen(seat) != 2 || *column < 0 || *column >= SEAT_COLUMNS || *row < 0 || *row >= SEAT_ROWS) {
        printf("Enter a Valid Seat Like B3.\n\n");
        return false;
    }

    if (!movies[movieIndex].seat[*row][*column]) {
        printf("This Seat is Already Booked.\n\n");
        return false;
    }

    return true;
}

// Reads one line safely. Anything longer than the buffer is thrown away.
void readLine(const char *prompt, char *text, int size) {
    printf("%s", prompt);
    fflush(stdout);

    if (fgets(text, size, stdin) == NULL) {
        printf("\n");
        exit(0);
    }

    if (strchr(text, '\n') == NULL) {
        int c;

        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }

    text[strcspn(text, "\r\n")] = '\0';
}

// Keeps asking until something is typed.
void readRequired(const char *prompt, char *text, int size) {
    while (1) {
        readLine(prompt, text, size);

        if (strlen(text) > 0)
            break;

        printf("This Can NOT be Empty.\n");
    }
}

// Returns -1 if the input is not a plain number.
int readNumber(const char *prompt) {
    char text[10];
    readLine(prompt, text, sizeof(text));

    if (strlen(text) == 0 || strspn(text, "0123456789") != strlen(text))
        return -1;

    return atoi(text);
}
