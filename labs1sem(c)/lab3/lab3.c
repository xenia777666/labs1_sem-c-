//1. В одномерном массиве, состоящем из к целых элементов, вычислить: - количество положительных элементов массива; - сумму элементов массива, расположенных после последнего элемента, равного нулю.
#include <stdio.h>
#include <time.h>
int main() {
    int choice = 0;
    int k;
    int chek0 = 0;
    int chek1 = 0;
    int chek2 = 0;
    printf("Введите количество элементов массива\n");
    while (chek1 != 1) {
        if (scanf("%d", &k) != 1 || getchar() != '\n' || k <= 0) {
            printf("Повторите ввод.\n");
            while (getchar() != '\n');
        } else {
            printf("Число: %d\n", k);
            chek1 += 1;
        }
    }

    int array[k];
    printf("Введите 1 если хотите ввести массив с клвиатуры, 2 если рандомом\n");
    while (chek0 != 1) {
        if (scanf("%d", &choice ) != 1 || getchar() != '\n' || choice > 2 || choice <= 0) {
            printf("Повторите ввод.\n");
            while (getchar() != '\n');
        } else {
            chek0 += 1;
        }
    }

    if (choice==2){
        // Ввод элементов массива рандомом
        for (int i = 0; i < k; i++) {
        array[i] = 100-rand() % 200; // Случайные числа от -99 до 99
        printf("%d ", array[i]);
        }
    }
    else {
        if (choice==1){
            // Ввод элементов массива c клавиатуры
            printf("Введите элемент массива: \n");
            for (int i = 0; i < k; i++) {
                while (chek2 != 1) {
                  if (scanf("%d", &array[i]) != 1) {
                  printf("Повторите ввод.\n");
                  while (getchar() != '\n');
                  }
                  else {
                  chek2 += 1;
                  }
                }
            chek2 -= 1;}
        }
    }

    int positiveCount = 0;
    int sumAfterLastZero = 0;
    int lastZeroIndex = -1;
    int ifZero = 0;

    for (int i = 0; i < k; i++) {
        // Подсчет положительных элементов
        if (array[i] > 0) {
            positiveCount++;
        }

        // Поиск последнего нуля
        if (array[i] == 0) {
            lastZeroIndex = i;
            ifZero+=1;
        }
    }

    // Сумма элементов после последнего нуля
    if (ifZero!=0) {
        for (int i = lastZeroIndex + 1; i < k; i++) {
            sumAfterLastZero += array[i];
        }
    }

    printf("Число положительных элементов: %d\n", positiveCount);
    printf("Сумма элементов после последнего нуля: %d\n", sumAfterLastZero);

    return 0;
}






