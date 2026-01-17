#include <stdio.h>
#include <stdlib.h>
#include <unistd. h>
#include <sys/wait. h>
#define PLIK "testowy.txt"

int main() {
    FILE *fp = fopen(PLIK, "w");
    if (!fp) {
        
        perror("Błąd otwarcia pliku");
        
        return 1;
    }

    // 2
    fprintf(fp, "1. [RODZIC] Wpis inicjalizujący\n");

    fclose(fp);
    // 3

    pid_t pid = fork();

    if (pid < 0) {
        perror("Błąd fork");
        return 1;
    }

    // 4

    if (pid == 0) {
        fp = fopen(PLIK, "a");

        if (!fp) {
            perror("Błąd otwarcia pliku (potomek)");
            exit(1);
        }

        fprintf(fp, "2. [POTOMEK] Wpis przetwórczy\n");

        fclose(fp);

        exit(0);
    }


    wait(NULL);
    // 6

    fp = fopen(PLIK, "a");

    if (!fp) {
        perror("Błąd otwarcia pliku (rodzic)");
        return 1;
    }

    fprintf(fp, "3. [RODZIC] Wpis kończący\n");

    fclose(fp);
    // 7
    printf("Zawartość pliku %s:\n", PLIK);

    fp = fopen(PLIK, "r");

    if (!fp) {
        perror("Błąd odczytu pliku");
        return 1;
    }

    char bufor[256];

    while (fgets(bufor, sizeof(bufor), fp)) {
        printf("%s", bufor);
    }

    fclose(fp);

    return 0;
}