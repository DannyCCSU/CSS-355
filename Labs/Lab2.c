#include <stdio.h>

int main(int argc, char * argv[]){
    // loop through command line args
    for(int i = 1; i < argc; i++){
        char * current_argv = argv [i];
        // make array to store string and index for tracking where to store each letter
        char string[100];
        int Index = 0;

        // loop over each char in current arg
        for(int j = 0; argv[i][j] != '\0'; j++){
            // convert char to ascii value for checking
            char ch = current_argv[j];
            int ascii = (int)ch;
            // check if the character is lowercase - add it to an array if so
            if(ascii >= 97 && ascii <= 122){
                string[Index] = (char)ascii;
                Index++;
                string[Index] = '\0';
                printf("%s\n", string);
            // if it's not lowercase, check if it is uppercase - if it is add 32 for lowercase ascii
            }else if(ascii >= 65 && ascii <= 90){
                ascii += 32;
                string[Index] = (char)ascii;
                Index++;
                string[Index] = '\0';
                printf("%s\n", string);
            // if it's not lowercase or uppercase continue to next 
            }else;
        }
    }
    return 0;
}