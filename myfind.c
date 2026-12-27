#include <sys/stat.h>
#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>

void make_mode_str(int current_mode, char *mode_str){

    strcpy(mode_str, "----------");

    // Checks for mode_str
    if (S_ISDIR(current_mode)) mode_str[0] = 'd';
    if (S_ISCHR(current_mode)) mode_str[0] = 'c';
    if (S_ISBLK(current_mode)) mode_str[0] = 'b';
    if (S_ISLNK(current_mode)) mode_str[0] = 'l';
    if (S_ISFIFO(current_mode)) mode_str[0] = 'p';
    if (S_ISSOCK(current_mode)) mode_str[0] = 's';

    if (current_mode & S_IRUSR) mode_str[1] = 'r';
    if (current_mode & S_IWUSR) mode_str[2] = 'w';
    if (current_mode & S_IXUSR) mode_str[3] = 'x';

    if (current_mode & S_IRGRP) mode_str[4] = 'r';
    if (current_mode & S_IWGRP) mode_str[5] = 'w';
    if (current_mode & S_IXGRP) mode_str[6] = 'x';

    if (current_mode & S_IROTH) mode_str[7] = 'r';
    if (current_mode & S_IWOTH) mode_str[8] = 'w';
    if (current_mode & S_IXOTH) mode_str[9] = 'x';

    // Setuid handling
    if (current_mode & S_ISUID) {
        if (current_mode & S_IXUSR) {
            mode_str[3] = 's';
        } else {
            mode_str[3] = 'S';
        }
    }

    // Setgid handling
    if (current_mode & S_ISGID) {
        if (current_mode & S_IXGRP) {
            mode_str[6] = 's';
        } else {
            mode_str[6] = 'S';
        }
    }

    // Sticky bit handling
    if (current_mode & S_ISVTX) {
        if (current_mode & S_IXOTH) {
            mode_str[9] = 't';
        } else {
            mode_str[9] = 'T';
        }
    }
}

void search_directory(char *current_directory, char *target) {

    struct stat bufp;

    DIR *dir_pointer;
    struct dirent *readdir_pointer;

    dir_pointer = opendir(current_directory);

    if (dir_pointer == NULL) {
        perror("Error opening directory");
        return;
    }

    while ((readdir_pointer = readdir(dir_pointer)) != NULL) {

        // skip current and parent directory
        if (strcmp(readdir_pointer->d_name, ".") != 0 && strcmp(readdir_pointer->d_name, "..") != 0) {

            char path[1024];

            // create full path to current entry
            snprintf(path, sizeof(path), "%s/%s", current_directory, readdir_pointer->d_name);

            if (stat(path, &bufp) == -1) {
                perror("Error in stat()");
                continue;
            }

            // check if filename contains search target
            if (!S_ISDIR(bufp.st_mode) && strstr(readdir_pointer->d_name, target) != NULL) {

                char mode_str[11];

                make_mode_str(bufp.st_mode, mode_str);

                printf("%s %s\n", path, mode_str);
            }

            // search inside directory if current entry is a directory
            if (S_ISDIR(bufp.st_mode)) {
                search_directory(path, target);
            }
        }
    }

    closedir(dir_pointer);
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Enter a filename to search for\n");
        return 1;
    }

    search_directory("/workspaces/codespaces-blank", argv[1]);

    return 0;
}