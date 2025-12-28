#include <stdio.h>
int main() {
    float length, width, height;

    printf("length: ");
    scanf("%f", &length);
    printf("width: ");
    scanf("%f", &width);
    printf("height: ");
    scanf("%f", &height);

    double s = 2 * (length * width + length * height + width * height);
    double v = length * width * height;

    printf("s: %.3lf", s);
    printf("v: %.3lf", v);

    return 0;
}
