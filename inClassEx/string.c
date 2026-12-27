#include <stdio.h>

int main(){

    // Strings are arrays of characters

    // use a pointer
    char *my_pointer = "Hello";
    // or an array 
    char my_string_array[10] = "Class";
    printf("My word : %s \n", my_pointer);
    printf("My letter : %c \n", my_pointer[0]);
    
    printf("\nMy word : %s \n", my_string_array);
    printf("My letter : %c \n\n", my_string_array[0]);

    for(int i = 0; i < 10; i++){
        printf("My word : %d \n", my_string_array[i]);
    }

    return 0;
}