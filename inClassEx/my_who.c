#include <stdio.h>
#include <fcntl.h>
#include <utmp.h>
#include <unistd.h>

int main(){

    struct utmp current_record;
    int utmp_id = open("/var/run/utmp", O_RDONLY);

    while(read(utmp_id, &current_record, sizeof(current_record)) == sizeof(current_record)){
        printf("%s ", current_record.ut_user);
        printf("%s \t", current_record.ut_line);
        printf("%d \n", current_record.ut_tv.tv_sec);
    }

    return 0;
}