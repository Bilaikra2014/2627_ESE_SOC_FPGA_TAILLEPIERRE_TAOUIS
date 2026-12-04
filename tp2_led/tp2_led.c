#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#define LED_SYSFS_PATH          "/sys/class/leds/hps_led0/brightness"
#define GPIO1_BASE_ADDR         0xFF709000U
#define PAGE_SIZE               4096U
#define GPIO_SWPORTA_DR_OFFSET  (0x00 / 4)
#define GPIO_SWPORTA_DDR_OFFSET (0x04 / 4)
#define LED_MASK                (1U << 24)

void blink_sysfs(void) {
    int fd = open(LED_SYSFS_PATH, O_WRONLY);
    if (fd < 0) {
        perror("Erreur ouverture sysfs");
        exit(EXIT_FAILURE);
    }
    printf("Clignotement via sysfs (Ctrl+C pour arrêter)...\n");
    while (1) {
        write(fd, "1", 1);
        usleep(500000);
        write(fd, "0", 1);
        usleep(500000);
    }
    close(fd);
}

void blink_mmap(void) {
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) {
        perror("Erreur ouverture /dev/mem");
        exit(EXIT_FAILURE);
    }
    void *map_base = mmap(NULL, PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, GPIO1_BASE_ADDR);
    if (map_base == MAP_FAILED) {
        perror("Erreur mmap");
        close(fd);
        exit(EXIT_FAILURE);
    }

    volatile uint32_t *gpio1 = (volatile uint32_t *)map_base;
    gpio1[GPIO_SWPORTA_DDR_OFFSET] |= LED_MASK;

    printf("Clignotement via mmap (Ctrl+C pour arrêter)...\n");
    while (1) {
        gpio1[GPIO_SWPORTA_DR_OFFSET] |= LED_MASK;
        usleep(500000);
        gpio1[GPIO_SWPORTA_DR_OFFSET] &= ~LED_MASK;
        usleep(500000);
    }

    munmap(map_base, PAGE_SIZE);
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage : %s <sysfs|mmap>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "sysfs") == 0) {
        blink_sysfs();
    } else if (strcmp(argv[1], "mmap") == 0) {
        blink_mmap();
    } else {
        fprintf(stderr, "Mode inconnu : %s (choisir sysfs ou mmap)\n", argv[1]);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
