#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }

    long long primary = 0;
    long long secondary = 0;

    for (int row = 0; row < n; row++) {
        for (int column = 0; column < n; column++) {
            int value;
            if (scanf("%d", &value) != 1) {
                return 0;
            }

            if (row == column) {
                primary += value;
            }
            if (row + column == n - 1) {
                secondary += value;
            }
        }
    }

    long long difference = primary - secondary;
    printf("%lld\n", difference < 0 ? -difference : difference);
    return 0;
}
