
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    int source, destination;
    char buffer[100];
    ssize_t n;

    source = open("input.txt", O_RDONLY);

    if (source < 0) {
        perror("Source file error");
        return 1;
    }

    destination = open("output.txt",
                       O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (destination < 0) {
        perror("Destination file error");
        close(source);
        return 1;
    }

    while ((n = read(source, buffer, sizeof(buffer))) > 0) {
        ssize_t total = 0;

        while (total < n) {
            ssize_t w = write(destination, buffer + total, n - total);

            if (w <= 0) {
                perror("Write error");
                close(source);
                close(destination);
                return 1;
            }

            total += w;
        }
    }

    if (n < 0)
        perror("Read error");

    if (close(source) < 0)
        perror("Source close error");

    if (close(destination) < 0)
        perror("Destination close error");

    if (n < 0)
        return 1;

    printf("File copied successfully!\n");

    return 0;
}
