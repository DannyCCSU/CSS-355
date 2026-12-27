#include <stdio.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <dirent.h>
#include <string.h>

// 1 open current directory
// 2 read ^
//     -> print (ls)
// 3 length of longest file
// 4 width of terminal

int findWidth(){
    struct winsize wbuf;

    if( ioctl(0, TIOCGWINSZ, &wbuf) != -1){
        return wbuf.ws_col;
    }

    return 0;
}

int do_ls(char * current_directory){

    DIR * directory_stream;
    struct dirent * current_entry;

    if((directory_stream = opendir(current_directory)) == NULL){
        printf("Error in opening the directory \n");
        return 1;
    }else{
        int longest = 0;

        while((current_entry = readdir(directory_stream)) != NULL){
            if(current_entry -> d_name[0] != '.'){
                
                int length = strlen(current_entry -> d_name);

                if(length > longest){
                    longest = length;
                }
            }
        }

        int winWidth = findWidth();
        int columnWidth = longest + 2;
        int columns = 1;

        if(columnWidth > 0 && winWidth > 0){
            columns = winWidth / columnWidth;
        }

        if(columns < 1){
            columns = 1;
        }

        closedir(directory_stream);

        directory_stream = opendir(current_directory);

        if(directory_stream == NULL){
            printf("Error in opening the directory\n");
            return 1;
        }

        int count = 0;

        while((current_entry = readdir(directory_stream)) != NULL){
            if(current_entry -> d_name[0] != '.'){
                printf("%-*s", columnWidth, current_entry -> d_name);
                count++;

                if(count % columns == 0){
                    printf("\n");
                }
            }
        }
        if(count % columns != 0){
            printf("\n");
        }
    }

    if(closedir(directory_stream) < 0){
        printf("Error in closing the directory \n");
    }
    return 0;
}
int main(int argc, char * argv[]){

    if(argc == 1){
        do_ls(".");
    }else{
        while(argc != 1){
            do_ls(argv[argc - 1]);
            argc--;
        }
    }

    return 0;
}