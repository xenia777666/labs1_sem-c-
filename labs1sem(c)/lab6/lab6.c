#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void hoar_sort(int **matrix,int *array, int left, int right, int cols)
{
    if (left >= right) return; // проверка, что массив не пустой

    int control_point = array[(right + left) / 2]; // находим контрольную точку с которой будем сравнивать
    int i = left; // определяем левую границу
    int j = right; // определяем правую границу

    while (i <= j) { // выполняем пока начало и конец не перешагнули через друг друга
        while (array[i] < control_point) i++; // указатель движется вправо пока не найдет больше опорного
        while (array[j] > control_point) j--; // указатель движется влево пока не найдет меньше опорного

        if (i <= j) { // если начало не перешагнуло конец (относительно опорного)
            int temp = array[i]; // то
            array[i] = array[j]; // меняем их
            array[j] = temp; // местами
            for(int k = 0; k < cols; ++k){
                temp = matrix[i][k];
                matrix[i][k] = matrix[j][k];
                matrix[j][k]= temp;
            }
            i++; // двигаемся дальше
            j--; // для продолжения поиска (гарантия пересечения, чтобы разбить массив)
        }
    }

    hoar_sort(matrix, array, left, j, cols); // рекурсивно вызываем для левой части массива
    hoar_sort(matrix, array, i, right, cols); // рекурсивно вызываем для правой части массива
}





void binary_verification(int *var01) {
    do {
        if (scanf("%d", var01) != 1) {
            printf("Ошибка ввода! Введите 0 либо 1\n");
            while (getchar() != '\n');
            continue;
        }
        if (*var01 < 0 || *var01 > 1) {
            printf("Ошибка ввода! Введите 0 либо 1\n");
            continue;
        }
    } while (*var01 < 0 || *var01 > 1);
}



void execute_verification(int *variable) {
    do {
        char input[100];
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Ошибка ввода, попробуйте ещё раз\n");
            continue;
        }
        if (sscanf(input, "%d", variable) != 1) {
            printf("Ошибка ввода, введите целое число\n");
            continue;
        }
        if (*variable < 1 || *variable > 50) {
            printf("Ошибка! Введите число в диапазоне от 1 до 50\n");
        }
    } while (*variable < 1 || *variable > 50);
}


void verification_for_elements(int *element) {
    while (scanf("%d", element) != 1) {  // проверка, чтобы было введено целое число
        printf("Ошибка ввода! Введите целое число\n");
        while (getchar() != '\n');  // очищаем буфер ввода
    }
}

int main(void) {

    int rows, cols, flag, k;
    srand((unsigned int) time(NULL));


    // проверка переменных на ввод
    printf("Введите количество строк от 1 до 50\n");
    execute_verification(&rows);

    printf("Введите количество столбцов от 1 до 50\n");
    execute_verification(&cols);


    // выделение памяти для двумерного массива
    int **array = (int**) calloc(rows, sizeof(int*));  // память для массива указателей (для строк)
    for (int i = 0; i < rows; i++) {
        array[i] = (int*) calloc(cols, sizeof(int));  // выделение памяти для каждого столбца
    }

    int* newArr = (int*)malloc(rows * sizeof(int));


    // создание матрицы
    printf("Выберите тип заполнения массива: (1 - случайные значения, 0 - ручной ввод)\n");
    binary_verification(&flag);  // обработка ввода 0 и 1


    if (flag == 1) {  // обработка случайных значений
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                array[i][j] = (rand() % 21) - 10;  // от -10 до 10
            }
        }
    } else if (flag == 0) {  // ручной ввод
        printf("Введите массив:\n");
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                printf("Введите элемент [%d][%d]: ", i + 1, j + 1);
                verification_for_elements(&array[i][j]);  // проверка ввода элемента
            }
        }
    }


    // вывод исходной матрицы
    printf("Исходная матрица:\n");
    for (int i = 0; i < rows; i++) {
        int row_sum = 0;
        for (int j = 0; j < cols; j++) {
            row_sum += array[i][j];
            printf("%d ", array[j][i]);
        }
        newArr[i] = row_sum;
        printf("\n");

    }

    for (int i = 0; i < rows; i++) {
        printf("(%d)", newArr[i]);
    }
    printf("\n");

    hoar_sort(array, newArr, 0, rows-1, cols);

    // вывод отсортированной матрицы
    printf("Отсортированная матрица:\n");
    for (int i = 0; i < rows; i++) {
        int row_sum = 0;
        for (int j = 0; j < cols; j++) {
            row_sum += array[i][j];
            printf("%d ", array[j][i]);
        }
        printf("\n");

    }

    for (int i = 0; i < rows; i++) {
        printf("(%d)", newArr[i]);
    }
    printf("\n");

    // очистка памяти
    for (int i = 0; i < rows; i++) {
        free(array[i]);
    }
    free(array);

    return 0;
}

// быстрая сортировка методом Хоара по возрастанию суммы элементов столбца



