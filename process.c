#include <unistd.h>
#include <stdio.h>

int main(){

    printf("Calling fork() \n");
    pid_t pid = fork();

    if(pid == 0){
        printf("I am the child \n");
        while(1){
            printf("Forever while \n");
        }
        // printf("Executing ls next ... \n");
        // char * args[] = {"ls", NULL};
        // execvp("ls", args);
        // printf("Execvp executed \n");
    }
    if(pid > 0){
        printf("I am the parent \n");
        wait(NULL);
        printf("Control is back to the parent");
    }
    
    printf("Fork executed \n");

    return 0;
}