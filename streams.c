#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

void fun(int signum){
    printf("Signal %d is received \n", signum);
    printf("handled by the custom function \n");
    exit(0);
}

int main(){

    signal(2, fun);

    for(int i = 0; i < 20; i++){
        printf("Hello Tuesday \n");
        sleep(1);
    }
}