#include <sys/types.h>
#include <dirent.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <pwd.h>
#include <grp.h>
#include <sys/time.h>
#include <time.h>

// open current directory
// Read -> file names
// stat(file names)
// struct stat 
//    -> print its attributes

int main(){

    DIR * directory_stream;
    struct dirent * directory_entry;
    struct stat statbuf;

    directory_stream = opendir(".");
    if(directory_stream == NULL){
        printf("Error in opening up the directory \n");
        return 1;
    }

    while((directory_entry = readdir(directory_stream)) != NULL){
        if(directory_entry -> d_name[0] != '.'){

            if((stat(directory_entry -> d_name, &statbuf)) < 0){
                printf("Error in the STAT sys call \n");
                exit(0);
            }

            char mode_str[11] = "----------";
            if((statbuf.st_mode & S_IFMT) == S_IFDIR){
                mode_str[0] = 'd';
            }

            if(statbuf.st_mode & S_IRUSR != 0){
                mode_str[1] = 'r';
            }

            if(statbuf.st_mode & S_IWUSR != 0){
                mode_str[2] = 'w';
            }

            if(statbuf.st_mode & S_IXUSR != 0){
                mode_str[3] = 'x';
            }

            if(statbuf.st_mode & S_IRGRP != 0){
                mode_str[4] = 'r';
            }

            if(statbuf.st_mode & S_IWGRP != 0){
                mode_str[5] = 'w';
            }

            if(statbuf.st_mode & S_IXGRP != 0){
                mode_str[6] = 'x';
            }

            if(statbuf.st_mode & S_IROTH != 0){
                mode_str[7] = 'r';
            }

            if(statbuf.st_mode & S_IWOTH != 0){
                mode_str[8] = 'w';
            }

            if(statbuf.st_mode & S_IXOTH != 0){
                mode_str[9] = 'x';
            }

            struct passwd * pwd;
            pwd = getpwuid(statbuf.st_uid);

            //char * string_we_have = ctime(&statbuf.st_mtim.tv_sec);
            //char * string_we_want = string_we_want

            printf("%s %ld %s %s %ld %s %s \n", mode_str, statbuf.st_nlink, pwd -> pw_name, getgrgid(statbuf.st_uid) -> gr_name, statbuf.st_size, ctime(&statbuf.st_mtim.tv_sec), directory_entry -> d_name);
        }
    }

    return 0;
}