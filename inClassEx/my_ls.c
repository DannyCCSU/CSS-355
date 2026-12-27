#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>

// get folder_name
// opendir (folder_name)
// readdir ()
//   -> print();

int do_ls(char * current_directory){

    DIR * directory_stream;
    struct dirent * current_entry;

    if((directory_stream = opendir(current_directory)) == NULL){
        printf("Error in opening the directory \n");
        return 1;
    }else{

        while( (current_entry = readdir(directory_stream)) != NULL){
            if(current_entry -> d_name[0] != '.'){
                printf("%s \n", current_entry -> d_name);
            }
        }
    }
    printf("\n");

    if(closedir(directory_stream) < 0){
        printf("Error in closing the directory \n");
    }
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