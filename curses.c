#include <curses.h>
#include <sys/time.h>
#include <signal.h>
#include <unistd.h>

int i = 10;

void alarm_handler(int sig){
    mvaddstr (i, i, "Timer triggered!");
    i++;
    refresh();
}

int main(){
    struct itimerval timer;
    // Initialize ncurses
    initscr();
    clear();
    mvaddstr(5, 10, "Waiting for timer ...");
    refresh();

    // Set signal handler for SIGALRM
    signal(SIGALRM, alarm_handler);

    // Configure timer : 5 s initial delay , 2 s interval
    timer.it_value.tv_sec = 2; // Initial delay ( seconds )
    timer.it_value.tv_usec = 0; // Initial delay ( microseconds )
    timer.it_interval.tv_sec = 2; // Periodic interval ( seconds )
    timer.it_interval.tv_usec = 0; // Periodic interval ( microseconds )

    // Set real - time timer
    setitimer(ITIMER_REAL, &timer, NULL);

    // Wait for user input to exit
    getch();

    // Clean up
    endwin();

    return 0;
}