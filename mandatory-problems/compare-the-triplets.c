#include <stdio.h>

int main(void) {
    int alice[3];
    int bob[3];

    for (int index = 0; index < 3; index++) {
        if (scanf("%d", &alice[index]) != 1) {
            return 0;
        }
    }
    for (int index = 0; index < 3; index++) {
        if (scanf("%d", &bob[index]) != 1) {
            return 0;
        }
    }

    int alice_score = 0;
    int bob_score = 0;
    for (int index = 0; index < 3; index++) {
        if (alice[index] > bob[index]) {
            alice_score++;
        } else if (bob[index] > alice[index]) {
            bob_score++;
        }
    }

    printf("%d %d\n", alice_score, bob_score);
    return 0;
}
