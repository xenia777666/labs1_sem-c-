#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
//таска 1
//Заполнить массив с клавиатуры. Удалить все элементы, которые
//меньше предыдущего.
/*

void inputArray(int** arr, int* size) {
    int chek = 0;
    printf("Введите размер массива: ");
    while (chek != 1) {
        if (scanf_s("%d", size) != 1 || *size <= 0) {
            printf("Повторите ввод.\n");
            while (getchar() != '\n');
        }
        else {
            chek += 1;
        }
    }

    *arr = (int*)malloc(*size * sizeof(int));
    printf("Введите элементы масиива:\n");
    for (int i = 0; i < *size; i++) {
        int cheek = 0;
        while (!cheek) {
            printf("Элемент [%d]: ", i);
            if (scanf_s("%d", &((*arr)[i])) != 1) {
                printf("Повторите ввод.\n");
                while (getchar() != '\n');
            }
            else {
                cheek = 1;
            }
        }
    }
}

void deleteSmallerElements(int** arr, int* size) {
    int* newArr = (int*)malloc(*size * sizeof(int)); //второй массив для результата с удалением элементов
    int newSize = 0;
    newArr[newSize] = (*arr)[0];
    for (int i = 1; i < *size; i++) {
        if ((*arr)[i] >= (*arr)[i - 1]) {
            newArr[newSize++] = (*arr)[i];
        }
    }
    free(*arr); // Освобождаем старую память
    *arr = newArr;
    *size = newSize; // Обновляем размер массива
}

void printArray(int* arr, int size) {
    printf("Массив: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
int main() {
    setlocale(LC_ALL, "RU"); //русификатор
    int* arr = NULL;
    int size = 0;
    inputArray(&arr, &size);
    printf("Исходный массив:\n");
    printArray(arr, size);

    deleteSmallerElements(&arr, &size);

    printf("Измененный массив:\n");
    printArray(arr, size);

    free(arr);
    return 0;
}


//таска2
//2. В двумерном массиве натуральных чисел продублировать все числа
//большие K. Количество чисел в строке может быть различным,
//последнее число - 0.
/*
void duplicateMoreThanK(int** array, int* row_sizes, int rows, int k) {
    for (int i = 0; i < rows; i++) {
        int current_size = row_sizes[i];
        int new_size = current_size; // колво элементов (размер) строки

        for (int j = 0; j < current_size - 1; j++) {  // Подсчитываем количество дубликатов для новой строки
            if (array[i][j] > k) {
                new_size++;
            }
        }

        int* new_row = (int*)malloc(new_size * sizeof(int)); // Создаем новую строку с увеличенным размером
        int new_index = 0;
        // Заполняем новую строку
        for (int j = 0; j < current_size - 1; j++) {
            new_row[new_index++] = array[i][j];
            if (array[i][j] > k) {
                new_row[new_index++] = array[i][j];
            }
        }
        new_row[new_index] = 0;  //последний =0

        free(array[i]);
        array[i] = new_row;
        row_sizes[i] = new_size;
    }
}

void inputArray(int*** array, int** row_sizes, int* rows) {
    printf("Введите количество строк: ");
    while (1) {
        if (scanf_s("%d", rows) != 1 || *rows <= 0) {
            printf("Повторите ввод: ");
            while (getchar() != '\n');
        }
        else {
            break;
        }
    }
    *array = (int**)malloc(*rows * sizeof(int*)); // Здесь *rows — количество строк, и мы выделяем память для массивов указателей (int*),
// где каждый указатель будет указывать на отдельную строку.
    *row_sizes = (int*)malloc(*rows * sizeof(int)); // Здесь мы выделяем память для массива целых чисел (int),
// который будет хранить количество элементов в каждой строке двумерного массива.

    for (int i = 0; i < *rows; i++) {
        int cols;
        printf("Введите количество чисел в строке %d (включая завершающий 0): ", i + 1);
        while (1) {  // Проверяем корректность ввода для количества столбцов
            if (scanf_s("%d", &cols) != 1 || cols <= 0) {
                printf("Повторите ввод: ");
                while (getchar() != '\n');  // Очищаем буфер ввода
            }
            else {
                break;
            }
        }
        (*array)[i] = (int*)malloc(cols * sizeof(int));
        (*row_sizes)[i] = cols;
        printf("Введите элементы строки %d (последний элемент должен быть 0):\n", i + 1);
        for (int j = 0; j < cols; j++) {
            while (1) {
                if (scanf_s("%d", &(*array)[i][j]) != 1) {
                    printf("Повторите ввод: ");
                    while (getchar() != '\n');
                }
                else {
                    break;
                }
            }
        }
    }
}

void randomizeArray(int*** array, int** row_sizes, int* rows) {
    printf("Введите количество строк: ");
    while (1) {
        if (scanf_s("%d", rows) != 1 || *rows <= 0) {
            printf("Повторите ввод: ");
            while (getchar() != '\n');
        }
        else {
            break;
        }
    }
    *array = (int**)malloc(*rows * sizeof(int*));
    *row_sizes = (int*)malloc(*rows * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < *rows; i++) {
        int cols = rand() % 5 + 3; // колво элементов строки от 3 до 7
        (*array)[i] = (int*)malloc(cols * sizeof(int));
        (*row_sizes)[i] = cols;
        for (int j = 0; j < cols - 1; j++) {
            (*array)[i][j] = rand() % 31;
        }
        (*array)[i][cols - 1] = 0;
    }
}

void printArray(int** array, int* row_sizes, int rows) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < row_sizes[i]; j++) {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }
}
// Функция для освобождения памяти
void freeArray(int** array, int rows) {
    for (int i = 0; i < rows; i++) {
        free(array[i]);
    }
    free(array);
}
int main() {
    setlocale(LC_ALL, "RU");
    int** array = NULL;
    int* row_sizes = NULL;
    int rows, k, choice;
    printf("Выберите способ заполнения массива:\n");
    printf("1. Ввести с клавиатуры\n");
    printf("2. Заполнить случайными значениями\n");
    printf("Ваш выбор: ");
    while (1) {
        if (scanf_s("%d", &choice) != 1) {
            printf("Повторите ввод.\n");
            while (getchar() != '\n');
        }
        else {
            if (choice == 1) {
                inputArray(&array, &row_sizes, &rows);
                break;
            }
            else if (choice == 2) {
                randomizeArray(&array, &row_sizes, &rows);
                break;
            }
            else {
                printf("Повторите ввод.\n");
                while (getchar() != '\n');
            }
        }
    }
    printf("Введите значение K: ");
    while (1) {
        if (scanf_s("%d", &k) != 1) {
            printf("Повторите ввод.\n");
            while (getchar() != '\n');
        }
        else {
            break;
        }
    }
    printf("Исходный массив:\n");
    printArray(array, row_sizes, rows);
    duplicateMoreThanK(array, row_sizes, rows, k);
    printf("Массив после обработки:\n");
    printArray(array, row_sizes, rows);
    freeArray(array, rows);
    free(row_sizes);
    return 0;
}*/




//таска 3
//3. Найти в матрице размером NxM седловую точку: элемент,
//минимальный в столбце и максимальный в строке. Удалить столбец в
//котором он находится

void input_array(int*** array, int* rows, int* cols) {
    printf("Введите колво строк и столбцов (N M): ");
    while (1) {
        if (scanf_s("%d %d", rows, cols) != 2 || *rows <= 0 || *cols <= 0) {
            printf("Повторите ввод (должны быть положительные числа): ");
            while (getchar() != '\n');
        }
        else {
            break;
        }
    }
    *array = (int**)malloc(*rows * sizeof(int*));// Выделяем память для массива указателей на строки матрицы
    for (int i = 0; i < *rows; i++) {
        (*array)[i] = (int*)malloc(*cols * sizeof(int)); // Для каждой строки выделяем память для столбцов
    }
    printf("Введите элементы матрицы:\n");
    for (int i = 0; i < *rows; i++) {
        for (int j = 0; j < *cols; j++) {
            while (1) {
                if (scanf_s("%d", &(*array)[i][j]) != 1) {
                    printf("Повторите ввод: ");
                    while (getchar() != '\n');
                }
                else {
                    break;
                }
            }
        }
    }
}

void randomize_array(int*** array, int* rows, int* cols) {
    printf("Введите колво строк и столбцов (N M): ");
    while (1) {
        if (scanf_s("%d %d", rows, cols) != 2 || *rows <= 0 || *cols <= 0) {
            printf("Повторите ввод (должны быть положительные числа): ");
            while (getchar() != '\n');
        }
        else {
            break;
        }
    }
    *array = (int**)malloc(*rows * sizeof(int*));
    for (int i = 0; i < *rows; i++) {
        (*array)[i] = (int*)malloc(*cols * sizeof(int));
    }
    srand(time(NULL));
    for (int i = 0; i < *rows; i++) {
        for (int j = 0; j < *cols; j++) {
            (*array)[i][j] = rand() % 31;
        }
    }
}

void print_array(int** array, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }
}
//поиск седловой точки
int find_saddle_point(int** array, int rows, int cols, int* saddle_row, int* saddle_col) {
    for (int i = 0; i < rows; i++) {
        int max_in_row = array[i][0];
        int max_col = 0;
        // Находим максимальный элемент в текущей строке
        for (int j = 1; j < cols; j++) {
            if (array[i][j] > max_in_row) {
                max_in_row = array[i][j];
                max_col = j;
            }
        }
        int is_saddle = 1;
        // Предполагаем, что текущий элемент — седловая точка
        // Проверяем, является ли найденный элемент минимальным в соответствующем столбце
        for (int k = 0; k < rows; k++) {
            if (array[k][max_col] < max_in_row) {
                is_saddle = 0; // Если элемент в столбце меньше, это не седловая точка
                break;
            }
        }
        if (is_saddle) {
            *saddle_row = i;
            *saddle_col = max_col;
            return 1;
        }
    }
    return 0;
}

void delete_column(int*** array, int* rows, int* cols, int col_to_delete) {
    for (int i = 0; i < *rows; i++) {
        // Сдвигаем элементы влево, чтобы удалить указанный столбец
        for (int j = col_to_delete; j < *cols - 1; j++) {
            (*array)[i][j] = (*array)[i][j + 1];
        }
        // Уменьшаем размер строки
        (*array)[i] = (int*)realloc((*array)[i], (*cols - 1) * sizeof(int));
    }
    (*cols)--;// Уменьшаем количество столбцов
}

void free_array(int** array, int rows) {
    for (int i = 0; i < rows; i++) {
        free(array[i]);
    }
    free(array);
}
int main() {
    setlocale(LC_ALL, "RU");
    int** array = NULL;
    int rows, cols, choice;
    int saddle_row, saddle_col; // Переменные для сохранения координат седловой точки
    printf("Выберите способ заполнения массива:\n");
    printf("1. Ввести с клавиатуры\n");
    printf("2. Заполнить случайными числами\n");
    printf("Ваш выбор: ");
    while (1) {
        if (scanf_s("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
            printf("Повторите ввод: ");
            while (getchar() != '\n');
        }
        else {
            break;
        }
    }
    if (choice == 1) {
        input_array(&array, &rows, &cols);
    }
    else {
        randomize_array(&array, &rows, &cols);
    }
    printf("Исходная матрица:\n");
    print_array(array, rows, cols);
    if (find_saddle_point(array, rows, cols, &saddle_row, &saddle_col)) {
        printf("Седловая точка найдена: значение %d на позиции (%d, %d)\n",
               array[saddle_row][saddle_col], saddle_row, saddle_col);
        delete_column(&array, &rows, &cols, saddle_col);
        printf("Матрица после удаления столбца:\n");
        print_array(array, rows, cols);
    }
    else {
        printf("Седловая точка не найдена.\n");
    }
    free_array(array, rows);
    return 0;
}




