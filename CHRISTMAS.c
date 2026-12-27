#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){

    char *days[] = {
        "first", "second", "third", "fourth", "fifth", "sixth", "seventh", "eighth", "nineth", "tenth", "eleventh", "twelfth"
    };

    char *gifts[] = {
        "A partridge in a pear tree", "Two turtle doves", "Three French hens", "Four calling birds", "Five golden rings", "Six geese a-laying", "Seven swans a-swimming", "Eight maids a-milking", "Nine ladies dancing", "Ten lords a-leaping", "Eleven pipers piping", "Twelve drummers drumming" 
    };

    for(int day = 1; day <= 12; day++){
        printf("\nOn the %s day of Christmas my true love gave to me,\n", days[day - 1]);

        fflush(stdout);

        pid_t pid = fork();

        if(pid == -1){
            printf("Fork failed");
            return 1;
        }
        if(pid == 0){
            for(int i = day - 1; i >= 0; i--){
                if(i == 0 && day > 1){
                    printf("and %s\n", gifts[i]);
                }
                else{
                    printf("%s\n", gifts[i]);
                }
            }

            return 0;
        }
        if(pid > 0){
            wait(NULL);
        }
    }

    return 0;
}