#include <stdio.h>

void pass_by_value(int v){
    printf("\nValue of v: %d \n", v);
    v++;
    printf("Value of v after increment: %d \n", v);
}

void pass_by_reference(int * v){
    printf("\nValue of v: %d \n", * v);
    *v = *v + 1;
    printf("Value of v after increment: %d \n", * v);
}

int main(){

    int my_array[5] = {10, 20, 30, 40, 50};
    printf("Elements of the array : %d \n", *(my_array + 1));

    printf("\nPass by reference: ");
    int temp = 70;
    pass_by_reference(&temp);
    printf("Value of temp: %d \n", temp);

    printf("\nPass by value: ");
    int temp2 = 70;
    pass_by_value(temp2);
    printf("Value of temp: %d \n", temp2);

    return 0;
}