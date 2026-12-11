#include <stdio.h>

int main(void) {
    char time[11];
    if (scanf("%10s", time) != 1) {
        return 0;
    }

    int hour = (time[0] - '0') * 10 + (time[1] - '0');
    if (time[8] == 'P' && hour != 12) {
        hour += 12;
    } else if (time[8] == 'A' && hour == 12) {
        hour = 0;
    }

    printf("%02d%c%c%c%c%c%c\n",
           hour, time[2], time[3], time[4], time[5],
           time[6], time[7]);
    return 0;
}
