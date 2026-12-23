#include <stdio.h>

int main(void)
{
    // 384400 km, in millimetres
    const double moonDistance = 384400.0 * 1000000;

    // start: paper of 0.1 mm, no fold
    double thickness = 0.1;
    int folds = 0;

    // each fold doubles the thickness
    while (thickness < moonDistance) {
        thickness = thickness * 2;
        folds = folds + 1;
    }

    // 1000000 mm are one kilometre
    printf("%d folds\n", folds);
    printf("%.0f km thick\n", thickness / 1000000);
    return 0;
}
