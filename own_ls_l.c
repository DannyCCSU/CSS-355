#include <sys/stat.h>
#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

int main() {

    char *fname; // pointer for filename in directory 
    struct stat bufp; // struct for stat() buffer

    DIR *dir_pointer; // pointer for current directory 
    struct dirent *readdir_pointer; // pointer for the current entry inside the current directory

    dir_pointer = opendir("."); // attempt to open and store pointer to current directory 

    if(dir_pointer == NULL){ // check if opendir() worked 
        printf("Error in opening up the directory\n");
        return 1; // end program and show there was an error
    }

    while ((readdir_pointer = readdir(dir_pointer)) != NULL) { // while there is something to read, read it
        if(readdir_pointer -> d_name[0] != '.'){ // make sure hidden files are not shown 

            fname = readdir_pointer->d_name; // set name of current file/directory to look at by accessing d_name which stores current file name

            if (stat(fname, &bufp) == -1) { // check if stat() failed which would return -1 if so
                perror("error in stat()\n"); // print the error and info on what caused it
                return 1; // end program
            }

            // MODE
            int current_mode = bufp.st_mode; // store current file's type / permissions

            char mode_str[11] = {0}; // make array to store the string that displays the permissions (11th spot is for '\0')
            strcpy(mode_str, "----------"); // copy ---------- + '\0' into mode_str

            // check file type and display in first spot of array
            if (S_ISDIR(current_mode)) mode_str[0] = 'd'; // directory
            if (S_ISCHR(current_mode)) mode_str[0] = 'c'; // character device 
            if (S_ISBLK(current_mode)) mode_str[0] = 'b'; // block device
            if (S_ISLNK(current_mode)) mode_str[0] = 'l'; // symbolic link
            if (S_ISFIFO(current_mode)) mode_str[0] = 'p'; // FIFO (named pipe)
            if (S_ISSOCK(current_mode)) mode_str[0] = 's'; // socket

            // check (using bitwise AND operation) and display RWX permissions for User Group Others using mask values from man 7 inode
            if (current_mode & S_IRUSR) mode_str[1] = 'r'; // User Read Permission
            if (current_mode & S_IWUSR) mode_str[2] = 'w'; // User Write Permission
            if (current_mode & S_IXUSR) mode_str[3] = 'x'; // User Execute Permission

            if (current_mode & S_IRGRP) mode_str[4] = 'r'; // Group Read Permission
            if (current_mode & S_IWGRP) mode_str[5] = 'w'; // Group Write Permission
            if (current_mode & S_IXGRP) mode_str[6] = 'x'; // Group Execute Permission

            if (current_mode & S_IROTH) mode_str[7] = 'r'; // Others Read Permission
            if (current_mode & S_IWOTH) mode_str[8] = 'w'; // Others Write Permission
            if (current_mode & S_IXOTH) mode_str[9] = 'x'; // Others Execute Permission
            

            // Setuid handling
            if (current_mode & S_ISUID) { // check if setuid is enabled
                if (current_mode & S_IXUSR) { // check if user has execute permission
                    mode_str[3] = 's'; // replace with s if both are true
                } else {
                    mode_str[3] = 'S'; // replace with S if just setuid is
                }
            }

            // Setgid handling
            if (current_mode & S_ISGID) { // check if setgid is enabled
                if (current_mode & S_IXGRP) { // check if group has execute permission
                    mode_str[6] = 's'; // replace with s if both are true
                } else {
                    mode_str[6] = 'S'; // replace with S if just setgid is
                }
            }

            // Sticky bit handling
            if (current_mode & S_ISVTX) { // check if sticky bit is enabled
                if (current_mode & S_IXOTH) { // check if others have execute permission
                    mode_str[9] = 't'; // replace with t if both are true
                } else {
                    mode_str[9] = 'T'; // replace with T if just sticky bit is
                }
            }

            // LINKS
            int links = bufp.st_nlink; // set variable "links" to the number of hard links a file has

            // OWNER
            char buf_user[20] = {0}; // allocate array space for username
            struct passwd *pw = getpwuid(bufp.st_uid); // get user's info using the userID

            if (pw == NULL) { // check if getpwuid() successfully found the user's info
                printf("Error in getting user name"); 
            } else {
                strcpy(buf_user, pw->pw_name); // if getpwuid() worked copy pw->pw_name into the array (buf_user)
            }

            // GROUP
            char buf_grp[20] = {0}; // allocate array space for group name 
            struct group *gr = getgrgid(bufp.st_gid); // get group's info using the groupID

            if (gr == NULL) { // check if getgrgid() successfully found the group's info
                printf("Error in getting group name");
            } else {
                strcpy(buf_grp, gr->gr_name); // if getgrgid() worked copy gr->gr_name into the array (buf_grp)
            }

            // SIZE 
            int size = bufp.st_size; // set variable "size" to the file size 

            // LAST MODIFIED
            char *last_mod = ctime(&bufp.st_mtime) + 4; // ctime(&bufp.st_mtime) gets the info on when the file was last modified and then +4 skips the day and the space following it

            // printf("MODE LINKS OWNER GROUP FILE_SIZE LAST_MODIFIED_TIME NAME\n");
            printf("%s %d %s %s %d %.12s %s\n", mode_str, links, buf_user, buf_grp, size, last_mod, fname); // format and print everything gathered in the code above - %.12s prints te first 12 characters of last_mod
        }
    }

    return 0; // end program (successfully)
}