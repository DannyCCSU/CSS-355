#include <stdio.h>
int main(){
    char my_char = 'C';
    int my_int = 3;
    float my_float = 4.5;
    double my_double = 0.333333333333;

    printf("my char is %c \n", my_char);
    printf("my int is %d \n", my_int);
    printf("my float is %f \n", my_float);
    printf("my double is %f \n", my_double);

    printf("\nmy int is %f : %c \n", my_float, my_char);
    printf("my float is %f : %c \n", my_float, my_char);

    // print your name in ASCII
    printf("\nMy name is %c%c%c%c%c%c! \n", 68, 97, 110, 105, 101, 108);

    return 0;
}