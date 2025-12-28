#include <stdio.h>
#include <math.h>

int main() {

    int x1, y1, x2, y2, x3, y3;
    printf("Enter the coordinates:");
    scanf("%d %d %d %d %d %d", &x1, &y1, &x2, &y2, &x3, &y3);


    double a = sqrt((x2 - x1)*(x2 - x1) + (y2 - y1)*(y2 - y1));
    double b = sqrt((x3 - x2)*(x3 - x2) + (y3 - y2)*(y3 - y2));
    double c = sqrt((x3 - x1)*(x3 - x1) + (y3 - y1)*(y3 - y1));

    //Определяем вид треугольника
    if (a * a + b * b == c * c || b * b + c * c == a * a || a * a + c * c == b * b) {
        printf("The triangle is rectangular.");
    } else if (a * a + b * b < c * c || b * b + c * c < a * a || a * a + c * c < b * b) {
        printf("The triangle is obtuse-angled.");
    } else {
        printf("The triangle is acute-angled.\n");
    }

    return 0;
}

