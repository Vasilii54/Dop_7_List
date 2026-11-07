#include <stdio.h>
#include <time.h>
#include <string.h>
int main() {
    time_t t = time(NULL);
    struct tm *now = localtime(&t); // Локальное время
    printf("Local time: %s\n", asctime(localtime(&t)));
    printf("%d\n", strlen(asctime(now)));
    // struct tm *utc_time = gmtime(&t); // Время в UTC
    // printf("UTC: %s", asctime(utc_time));

    return 0;
}
