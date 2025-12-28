#include <stdio.h>
#include <math.h>
int main() {
    double a, b;
    printf("Enter the coordinates of the point M(a, b): ");
    scanf("%lf %lf", &a, &b);

    double distance = sqrt(a * a + b * b);

    if (distance <= 1 && b > 0) {
        printf("The point M(%.2f, %.2f) is inside the upper part of the unit circle.\n", a, b);
    } else {
        printf("The point M(%.2f, %.2f) is outside the upper part of the unit circle.\n", a, b);
    }

    return 0;
}