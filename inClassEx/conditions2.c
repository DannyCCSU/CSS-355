#include <stdio.h>
int main(){

    int i = 0 , sum = 0, sum2 = 0, sumOdd = 0;
    while(i <= 100){
        sum += i;
        i++;
    }
    printf("While loop Sum is: %d \n", sum);

    for(int i = 0; i <= 100; i++){
        sum2 += i;
    }
    printf("For loop Sum is: %d \n", sum2);

    for(int i = 1; i <= 100; i += 2){
        sumOdd += i;
    }
    printf("Odd For loop Sum is: %d \n", sumOdd);

    return 0;
}