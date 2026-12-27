#include <stdio.h>
#include <math.h>

int area_of_a_rectangle(int, int);

int main(){
   int A1 = area_of_a_rectangle(8, 10);
   int A2 = area_of_a_rectangle(4, 3);

   printf("Highlighted region: %d \n", A1 - A2);
   
   // Could have also done:
   //printf("Answer is: %d \n", area_of_a_rectangle(8, 10) - area_of_a_rectangle(4, 3));

   return 0;
}

int area_of_a_rectangle(int length, int width){
    int area = length * width;
    return area;
}