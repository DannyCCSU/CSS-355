/* 1 Create empty file : "merge 1 & 3"
   2 Open the src
   3 Open the dest : "merge 1 & 3"
   4 Read from src
   5 Write to the dest
   6 Close src/dest 
   
   cp filename.c newfilename.c
   gcc newfilename.c */

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
int main(int argc, char * argv[]){
    char buffer[10] = {0};

    if(argc != 3){
        printf("Enter correct number of args \n");
        return 1;
    }

    // open src file (Step 2)
    int fd_src = open(argv[1], O_RDONLY);
    if(fd_src < 0){
        printf("File %s not found \n", argv[1]);
    }

    // open/create destination file (Step 1 & 3 merged)
    int fd_dest = open(argv[2], O_CREAT | O_WRONLY, 0666);
    //printf("fs_dest : %d \n", fd_dest);

    //printf("Flags O_RDONLY : %d \n", O_RDONLY);
    //printf("Flags O_WRONLY : %d \n", O_WRONLY);
    //printf("Flags O_CREAT : %d \n", O_CREAT);

    // Read from src (Step 4)
    while(read(fd_src, buffer, sizeof(buffer)) > 0){
        printf("%s", buffer);
        write(fd_dest, buffer, sizeof(buffer));
        //if(write(fd_dest, buffer, sizeof(buffer)) < 0) {check error}
    }

    // to check permissions "$ls -l"
    // rw-rw-rw , Owner Group Everyone_Else
    // to change perms "$chmod permission_to_change filename"
    // permission to change:
    // 

    return 0;
}
