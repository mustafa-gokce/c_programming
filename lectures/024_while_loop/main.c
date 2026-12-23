#include <stdio.h>

int main(void)
{
    // 384400 km, in millimetres
    const double moonDistance = 384400.0 * 1000000;

    // start with paper of 0.1 mm and no fold
    double thickness = 0.1;
    int foldCount = 0;

    // fold the paper, each fold doubles the thickness
    while (thickness < moonDistance) {
        thickness = thickness * 2;
        foldCount = foldCount + 1;
    }

    // show the result, 1000000 mm are one kilometre
    printf("%d folds\n", foldCount);
    printf("%.0f km thick\n", thickness / 1000000);
    return 0;
}
