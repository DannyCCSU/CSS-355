#include <stdio.h>
#include <math.h>

void area_of_a_square (int);
void area_of_a_rectangle(int, int);

void print_a_variable(){
    int price = 10;
    printf("price inside the print function: %d \n", price);
}

int main(){
    area_of_a_square(5);
    area_of_a_rectangle(5,3);

    int price = 5;
    printf("\nprice inside the main function: %d \n", price);
    print_a_variable();
    return 0;
}

void area_of_a_square(int length){
    int area = length * length;
    printf("Area of the square: %d \n", area);
}

void area_of_a_rectangle(int length, int width){
    int area = length * width;
    printf("Area of the rectangle: %d \n", area);
}