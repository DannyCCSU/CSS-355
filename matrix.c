#include <curses.h>
#include <sys/time.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

void makeRow(){
    char characters[6] = {'0', '1', ' ', ' ', ' ', ' '};

    move(0,0);

    for(int i = 0; i < COLS; i++){
        int random = rand() % 6;
        addch(characters[random]);
    }
}

void my_fun(int sig){
    move(0,0);
    insertln();
    makeRow();
    refresh();
}

void quit(int sig){
    clear();
    refresh();
    endwin();
    exit(0);
}

int main(int argc, char *argv[]){
    struct itimerval timer;

    if(argc != 2){
        printf("Invalid number of arguments\n");
        return 1;
    }

    int speed = 0;

    for(int i = 0; argv[1][i] != '\0'; i++){
        if(argv[1][i] < '0' || argv[1][i] > '9'){
            printf("Please enter a number.\n");
            return 1;
        }

        speed = speed * 10 + (argv[1][i] - '0');

        if(speed > 99){
            printf("Speed must be between 1 and 99.\n");
            return 1;
        }
    }

    if(speed < 1){
        printf("Speed must be between 1 and 99.\n");
        return 1;
    }

    initscr();
    clear();

    signal(SIGALRM, my_fun);
    signal(SIGINT, quit);

    timer.it_value.tv_sec = 0;
    timer.it_value.tv_usec = (100 - speed) * 10000;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = (100 - speed) * 10000;

    setitimer(ITIMER_REAL, &timer, NULL);

    refresh();

    while(1){
        pause();
    }

    return 0;
}