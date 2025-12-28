#include <stdio.h>
#include <stdlib.h>

// Функция для вычисления суммы элементов столбца
int columnSum(int** matrix, int rows, int col) {
    int sum = 0;
    for (int i = 0; i < rows; i++) {
        sum += matrix[i][col];
    }
    return sum;
}

// Функция для обмена двух столбцов в матрице
void swapColumns(int** matrix, int rows, int col1, int col2) {
    for (int i = 0; i < rows; i++) {
        int temp = matrix[i][col1];
        matrix[i][col1] = matrix[i][col2];
        matrix[i][col2] = temp;
    }
}

// Функция быстрой сортировки для сортировки столбцов по убыванию суммы
void quickSort(int** matrix, int* sums, int left, int right) {
    if (left < right) {
        int pivot = sums[right];
        int partitionIndex = left;

        for (int i = left; i < right; i++) {
            if (sums[i] > pivot) { // Сортируем по убыванию
                swapColumns(matrix, left, i);
                int temp = sums[left];
                sums[left] = sums[i];
                sums[i] = temp;
                left++;
            }
        }
        swapColumns(matrix, left, right);
        int temp = sums[left];
        sums[left] = sums[right];
        sums[right] = temp;

        // Рекурсивные вызовы для сортировки
        quickSort(matrix, sums, partitionIndex, left - 1);
        quickSort(matrix, sums, left + 1, right);
    }
}

int main() {
    int rows, cols;

    printf("Введите количество строк (N): ");
    scanf("%d", &rows);
    printf("Введите количество столбцов (M): ");
    scanf("%d", &cols);

    // Динамическое выделение памяти для матрицы
    int** matrix = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
    }

    // Ввод элементов матрицы
    printf("Введите элементы матрицы:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    // Массив для хранения сумм столбцов
    int* sums = (int*)malloc(cols * sizeof(int));
    for (int j = 0; j < cols; j++) {
        sums[j] = columnSum(matrix, rows, j);
    }

    // Сортировка столбцов по убыванию суммы
    quickSort(matrix, sums, 0, cols - 1);

    // Вывод отсортированной матрицы
    printf("Отсортированная матрица по убыванию суммы столбцов:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Освобождение памяти
    free(sums);
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}