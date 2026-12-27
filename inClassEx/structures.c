#include <stdio.h>

struct Students{
        char * name;
        unsigned int age;
        char grade;
    };
    
void print_a_structure(struct Students *stu){
    printf("\nName is: %s \n", stu->name);
    printf("Age is: %d \n", (*stu).age);
    printf("Grade is: %c \n", stu->grade);
}

int main(){
    struct Students s1, s2, s3, s4;

    s1.name = "Kem";
    s1.age = 50;
    s1.grade = 'A';

    s2.name = "Jhaelin";
    s2.age = 16;
    s2.grade = 'F';

    s3.name = "Josh";
    s3.age = 98;
    s3.grade = 'B';

    s4.name = "AI Student 5871";
    s4.age = 2;
    s4.grade = 'D';

    print_a_structure(&s1);
    print_a_structure(&s2);
    print_a_structure(&s3);
    print_a_structure(&s4);

    s1.name = "Daniel";
    s1.age = 20;
    print_a_structure(&s1);
    return 0;
}