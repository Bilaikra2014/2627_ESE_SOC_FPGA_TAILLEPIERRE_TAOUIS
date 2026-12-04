#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define LED_PATH "/sys/class/leds/hps_led0/brightness"

int main(void) {
    int fd = open(LED_PATH, O_WRONLY);
    if (fd < 0) {
        perror("Erreur ouverture");
        return EXIT_FAILURE;
    }

    while (1) {
        write(fd, "1", 1);
        usleep(500000);
        write(fd, "0", 1);
        usleep(500000);
    }

    close(fd);
    return EXIT_SUCCESS;
}
