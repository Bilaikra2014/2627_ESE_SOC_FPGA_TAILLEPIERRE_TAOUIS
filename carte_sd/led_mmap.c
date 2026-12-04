#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

#define GPIO1_BASE_ADDR         0xFF709000U
#define PAGE_SIZE               4096U
#define GPIO_SWPORTA_DR_OFFSET  (0x00 / 4)
#define GPIO_SWPORTA_DDR_OFFSET (0x04 / 4)
#define LED_MASK                (1U << 24)

int main(void) {
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) {
        perror("Erreur ouverture /dev/mem");
        return EXIT_FAILURE;
    }

    void *map_base = mmap(NULL, PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, GPIO1_BASE_ADDR);
    if (map_base == MAP_FAILED) {
        perror("Erreur mmap");
        close(fd);
        return EXIT_FAILURE;
    }

    volatile uint32_t *gpio1 = (volatile uint32_t *)map_base;
    gpio1[GPIO_SWPORTA_DDR_OFFSET] |= LED_MASK;

    while (1) {
        gpio1[GPIO_SWPORTA_DR_OFFSET] |= LED_MASK;
        usleep(500000);
        gpio1[GPIO_SWPORTA_DR_OFFSET] &= ~LED_MASK;
        usleep(500000);
    }

    munmap(map_base, PAGE_SIZE);
    close(fd);
    return EXIT_SUCCESS;
}
