#include <stdio.h>

void fun(int *p){
    int q = 40;
    //p = &q;
    // To change the value: de reference the pointer , when using line below comment out line above and vice versa
    * p = 100;
}

int main(){

    int r = 30;
    int * p = &r;

    fun(p);
    printf("%d\n", *p);
}