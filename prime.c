#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <termios.h>

int largest_prime = 2;

void fun(int signum){
    struct termios old_settings, new_settings;
    char answer;

    printf("\n%d     Quit [y/n]? ", largest_prime);
    fflush(stdout);

    // Get current terminal settings
    tcgetattr(STDIN_FILENO, &old_settings);

    // Change terminal to non-canonical mode
    new_settings = old_settings;
    new_settings.c_lflag &= ~ICANON;
    new_settings.c_cc[VMIN] = 1;
    new_settings.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);

    // Read one character
    answer = getchar();

    // Restore original terminal settings
    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);

    printf("\n");

    if (answer == 'y' || answer == 'Y') {
        exit(0);
    }
}

void primes(){
    int num = 2;

    while(1){
        int isPrime = 1;

        for(int i = 2; i < num; i++){
            if(num % i == 0){
                isPrime = 0;
                break;
            }
        }

        if(isPrime == 1){
            largest_prime = num;
        }

        num++;
    }
}

int main(){
    signal(SIGINT, fun);

    primes();

    return 0;
}