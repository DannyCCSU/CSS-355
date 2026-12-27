#include <stdio.h>
int main(){

    float far = 75;
    float celcius = (far - 32) * 5/9;

    printf("Temp in celcius: %.3f \n", celcius);

    // Convert C -> F
    float cel = 20;
    float fah = (cel * 9 / 5) + 32;

    printf("Temp in fahreneit: %.3f \n", fah);

    return 0;
}