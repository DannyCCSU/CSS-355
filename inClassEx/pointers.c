#include <stdio.h>

int main(){
    int value = 5;

    // use * to make a variable have a pointer
    int *any_name = &value;

    printf("value: %d \n", value);
    // de reference the pointer to go find the varible *any_name
    printf("address of the variable value: %d \n", *any_name);
    // how to find the memory address value 
    printf("address of the variable value: %p \n", (void*)any_name);

    int temp = 50;
    int * pointer_to_temp = &temp;

    * pointer_to_temp = 100;

    printf("\nAccess temp via pointer : %d \n", *pointer_to_temp);

    return 0;
}