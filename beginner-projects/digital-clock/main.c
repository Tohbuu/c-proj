#include <stdio.h>
#include <time.h>
#include <unistd.h>

int main(void) {
    time_t now;
    struct tm *currentTime;
    char buffer[64];

    printf("Digital Clock\n");
    printf("Press Ctrl+C to stop.\n");

    while (1) {
        time(&now);
        currentTime = localtime(&now);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", currentTime);

        printf("\r%s", buffer);
        fflush(stdout);
        sleep(1);
    }

    return 0;
}
