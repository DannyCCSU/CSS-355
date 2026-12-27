#include <stdio.h>

int n, i = 1;

int fizzBuzz(int num){
    if(num % 3 == 0 && num % 5 == 0){
        printf("FizzBuzz\n");
    } else if(num % 3 == 0){
        printf("Fizz\n");
    } else if(num % 5 == 0){
        printf("Buzz\n");
    } else{
        printf("%d\n", i);
    }
}

int main(){
printf("Enter an arbitrary integer: ");
scanf("%d", &n);

    if(n < 0){
        printf("Please enter a positive integer. \n");
    }
    else{
        while(i <= n){
            fizzBuzz(i);
            i++;
        }
    }
    return 0;
}