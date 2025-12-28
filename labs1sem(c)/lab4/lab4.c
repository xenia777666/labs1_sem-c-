#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>
//1.Дана целочисленная квадратная матрица. Определить произведение элементов в тех
//строках, которые не содержат отрицательных элементов; максимум среди сумм элементов
//диагоналей, параллельных главной диагонали матрицы

//2. Найти в матрице первую строку, все элементы которой равны нулю. Все элементы
//столбца с таким же номером уменьшить вдвое

//3.В квадратной матрице размером NxN найти максимальный нечетный элемент в 4-ой
//области  (левый треугольник квадрата)

void findMax(int array[100][100], int strings){
    int max=-99999999;
    for (int i = 0; i < strings; i++) {
        for (int j = 0; j < i + 1 && i + j <= strings - 1; j++)
        {
            if (array[i][j] > max && array[i][j] % 2 != 0)
                max = array[i][j]; //максимальный нечетный
        }

    }
    printf("%d ", max);
}

void findStringNulls(int array[100][100], int strings, int columns) {
    int num = -9;
    for (int i = 0; i < strings; i++) {
        int summ = 0;
        for (int j = 0; j < columns; ++j) {
            summ = summ + array[i][j];
        }
        if (summ==0){ //если все ==0
            num=i;
            break;
        }
    }

    if (num>=0){
        printf("%d \n",num+1);



        for (int i = 0; i < strings; ++i) {

            for (int j = 0; j < columns; j++) {
                if(j==num){
                    double k =(array[i][j])/2;
                    printf("%.1lf ", k);}
                else{
                printf("%d ", array[i][j]);}
        }
        printf("\n");}
    }

    else{printf("Нет строк из 0 \n");}
}


void notNegativeDigits(int array[100][100], int strings, int columns) { //Функция для определения произведения в строках без отриц.эл.
    for (int i = 0; i < strings; i++) {
        int flag = 1;
        long long res = 1;
        for (int j = 0; j < columns; ++j) {
            if (array[i][j] < 0) {
                flag = 0;
                break; //если нашли отриц. - стоп
            }
            res = res*array[i][j]; //
        }
        if (flag == 1) {
            printf("%ld ", res);
        }
    }
    printf("\n");
}


void maxSumOfDiagonals(int array[100][100], int strings, int columns) {
    long long maxSum = -2147483648;
    // Суммы диагоналей выше главной диагонали
    for (int i = 1; i < strings; i++) {
        int sum = 0;
        for (int j = 0; j < columns - i; j++) {
            sum += array[j][j + i];
        }
        if (sum > maxSum) {
            maxSum = sum;
        }
    }
    // Суммы диагоналей ниже главной диагонали
    for (int i = 1; i < strings; i++) {
        int sum = 0;
        for (int j = 0; j < columns - i; j++) {
            sum += array[j + i][j];
        }
        if (sum > maxSum) {
            maxSum = sum;
        }
    }
    printf("%ld\n", maxSum);
}


void scanf_choice(int *choice) {

    printf("Введите 1, если хотите заполнить массив вручную или введите 2 для автоматического заполнения (для выхода нажмите 3): ");
    while (scanf_s("%d", choice) != 1 || getchar() != '\n' || *choice > 3 || *choice <= 0) {
        printf("Введите 1, если хотите заполнить массив вручную или введите 2 для автоматического заполнения (для выхода нажмите 3): \n");
        rewind(stdin);
    }
}

void printMatrix(int array[100][100], int strings, int columns) {

    for (int i = 0; i < strings; ++i) {
        for (int j = 0; j < columns; j++) {
            printf("%4d ", array[i][j]);
        }
        printf("\n\n");
    }
}

void scanf_strings(int *strings) {
    printf("Введите количество строк в массиве: ");
    while (scanf_s("%d", strings) != 1 || *strings < 1 || getchar() != '\n' || *strings > 100) {       //Проверка на ввод значений
        printf("Введите количество строк в массиве (0 < array_size < 100)\n");
        rewind(stdin);
    }
}

void scanf_columns(int* columns) {
    printf("Введите количество столбцов в массиве: ");
    while (scanf_s("%d", columns) != 1 || *columns < 1 || getchar() != '\n' || *columns > 100) {       //Проверка на ввод значений
        printf("Введите количество столбцов в массиве (0 < array_size < 100)\n");
        rewind(stdin);
    }
}
void randomMatrix(int array[100][100], int strings, int columns) {
    for (int i = 0; i != strings; i++) {
        for (int j = 0; j != columns; j++) {
            array[i][j] =  -100 + rand() % 201;
        }
    }
}
void scanf_input(int* input) {
    printf("Введите элемент массива: ");
    while (scanf_s("%d", input) != 1  || getchar() != '\n') {  //Проверка на ввод значений
        printf("Введите целое число\n");
        rewind(stdin);
    }
}
void inputZ(int strings, int columns, int array[100][100], int input) {
    for (int i = 0; i < strings; i++) {
        for (int j = 0; j < columns; j++) {
            scanf_input(&input);
            array[i][j] = input;
        }
    }
}
void correctinput(int* k) {
    printf("\nЕсли хотите продолжить введите любое число, если хотите выйти введите 3: ");

    while (scanf_s("%d", k) != 1 || getchar() != '\n') {
        printf("Введите любое число если хотите продолжить (для выхода нажмите 3): \n");
        rewind(stdin);
    }
}




int main() {
    setlocale(LC_ALL, "Russiun");
    srand(time(NULL));
    int array[100][100];
    int choice = 0, strings = 0, columns = 0;
    int input = 0;
    int k = 0;
    while (1) {

        scanf_choice(&choice);
        if (choice == 3) {
            break;
        }
        if (choice == 1) {
            scanf_strings(&strings);
            scanf_columns(&columns);
            inputZ(strings, columns, array, input);
            printf("Вот ваш начальный массив:\n");
            printMatrix(array, strings, columns);
            // notNegativeDigits(array, strings, columns);
            // maxSumOfDiagonals(array, strings, columns);
            //findStringNulls(array, strings, columns); таск 2
            findMax(array, strings);



            correctinput(&k);
            if (k == 3) {
                break;
            }
            else {
                continue;
            }
        }
        else if (choice == 2) {
            scanf_strings(&strings);
            scanf_columns(&columns);
            printf("Вот ваш начальный массив:\n");
            randomMatrix(array, strings, columns);
            printMatrix(array, strings, columns);
           // notNegativeDigits(array, strings, columns);
           // maxSumOfDiagonals(array, strings, columns);
            //findStringNulls(array, strings, columns); таск 2
            findMax(array, strings);

            correctinput(&k);
            if (k == 3) {
                break;
            }
            else {
                continue;
            }

        }
        return 0;
    }
}
