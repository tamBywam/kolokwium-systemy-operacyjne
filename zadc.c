#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {


    if (argc != 2) {
        
        fprintf(stderr, "błąd");
        return 1;
    }

    int n = atoi(argv[1]);

    if (n < 1) {        
        fprintf(stderr, "błąd");
        return 1;
    }

    printf("Proces główny PID: %d\n", getpid());

    printf("Tworzenie %d procesów potomnych...\n\n", n);

    for (int i = 0; i < n; i++) {

        pid_t pid = fork();

        if (pid < 0) {            
            perror("Błąd fork");
            return 1;
        }

        if (pid == 0) {
            
            printf("Potomek %d: PID=%d, PPID=%d\n", i, getpid(), getppid());
            
            exit(i + 1);
        }
    }

    printf("\nOdbieranie statusów zakończenia:\n");

    for (int i = 0; i < n; i++) {

        int status;
        pid_t pid = wait(&status);

        if (WIFEXITED(status)) {

            printf("Proces %d zakończony z kodem:  %d\n", pid, WEXITSTATUS(status));
        }
    }

    printf("\nWszystkie procesy potomne zakończone.\n");
    
    return 0;
}

