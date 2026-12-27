#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {

    int e = 0;
    int n = 0;
    int s = 0;
    int start = 1;

    // check for options
    if (argc > 1 && argv[1][0] == '-') {
        for (int i = 1; argv[1][i] != '\0'; i++) {
            if (argv[1][i] == 'e') {
                e = 1;
            }
            else if (argv[1][i] == 'n') {
                n = 1;
            }
            else if (argv[1][i] == 's') {
                s = 1;
            }
            else {
                printf("Invalid option.\n");
                return 1;
            }
        }
        start = 2;
    }

    // check for correct number of arguments
    if (start >= argc) {
        printf("Enter correct number of args\n");
        return 1;
    }

    char buffer[10];
    char lineBuffer[1000];

    int lineLength = 0;
    int lineNumber = 1;
    int hasText = 0;

    // loop through each file
    for (int i = start; i < argc; i++) {

        // open file for reading
        int fd = open(argv[i], O_RDONLY);

        if (fd < 0) {
            printf("Cannot open file %s\n", argv[i]);
        }
        else {
            int bytes_read;

            // read file into buffer until end of file
            while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {

                // loop through characters in buffer
                for (int j = 0; j < bytes_read; j++) {

                    char c = buffer[j];

                    // store characters until end of line
                    if (c != '\n') {
                        if (lineLength >= sizeof(lineBuffer)) {
                            printf("Line is too long.\n");
                            close(fd);
                            return 1;
                        }

                        lineBuffer[lineLength] = c;
                        lineLength++;

                        // check if line contains text
                        if (c != ' ' && c != '\t' && c != '\r'
                            && c != '\v' && c != '\f') {
                            hasText = 1;
                        }
                    }
                    else {

                        // print line unless -s removes it
                        if (s == 0 || hasText == 1) {

                            if (n == 1) {
                                printf("%d  ", lineNumber);
                                lineNumber++;
                            }

                            // print characters in line
                            for (int k = 0; k < lineLength; k++) {
                                printf("%c", lineBuffer[k]);
                            }

                            if (e == 1) {
                                printf("$");
                            }

                            printf("\n");
                        }

                        // reset for next line
                        lineLength = 0;
                        hasText = 0;
                    }
                }
            }

            // check for read errors
            if (bytes_read < 0) {
                printf("Error reading file %s\n", argv[i]);
                close(fd);
                return 1;
            }

            close(fd);
        }
    }

    // print remaining characters if file has no final newline
    if (lineLength > 0 && (s == 0 || hasText == 1)) {

        if (n == 1) {
            printf("%d  ", lineNumber);
        }

        for (int k = 0; k < lineLength; k++) {
            printf("%c", lineBuffer[k]);
        }
    }
    return 0;
}