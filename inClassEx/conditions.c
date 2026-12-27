#include <stdio.h>
int main(){

    int price = 60;
    int wind = 0;
    if(price < 50){
        printf("Buy now ! \n");
    } else if (price == 50){
        printf("Try to get a better price");
    }else{
        printf("Don't Buy \n");
    }

    char team_letter;

    printf("\nEnter a letter: ");
    scanf("%c", &team_letter);
    printf("Letter entered: %c\n", team_letter);

    switch(team_letter){
        case 'A':
            printf("Alabama \n");
            break;
        case 'B':
            printf("Baylor \n");
            break;
        case 'C':
            printf("CCSU \n");
            break;
        case 'N':
            printf("Nebraska \n");
            break;
        default:
            printf("All other teams suck! \n");
    }

    return 0;
}