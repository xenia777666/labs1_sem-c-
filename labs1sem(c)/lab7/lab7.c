#include <stdio.h>
#include <stdlib.h>
//1. Дана строка. Найти самое часто встречающееся слово в ней
// Функция для проверки является ли символ разделителем
int isDelimiter(char c) {
    return c == ' ' || c == '\n' || c == '\t' || c == '\0';
}


// Функция для преобразования символа в нижний регистр
char toLowerCustom(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    } return c;
}


// Функция для сравнения слов
int compareWords(const char* word1, const char* word2) {
    int i = 0;
    while (word1[i] != '\0' && word2[i] != '\0') {
        char c1 = toLowerCustom(word1[i]);
        char c2 = toLowerCustom(word2[i]);
        if (c1 != c2) {
            return 0;
        }
        i++;
    }
    // Проверяем, что обе строки завершились одновременно
    // Если обе строки достигли конца, значит они равны
    return word1[i] == '\0' && word2[i] == '\0';
}


// Функция для копирования слова
char* copyWord(const char* start, int length) {
    char* word = malloc(length + 1);//создаем динамический массив чаров длиной на 1 больше чем само слово для нуль терминатора
    for (int i = 0; i < length; i++) {
        word[i] = toLowerCustom(start[i]); //копируем слово превращая большие буковки в маленькие
    }
    word[length] = '\0';
    return word;
}


// Функция для считывания строки
char* readLine() {
    char* buffer = malloc(1);
    int size = 0, capacity = 1, c;
    while ((c = getchar()) != '\n' && c != EOF) { //считываем символы из строки пока не конец файла
        if (size + 1 >= capacity) { // еслі размер больше емкостии
            capacity *= 2; // увеличиваем емкость
            char* newBuffer = realloc(buffer, capacity); // создаем новый массив размером больше
            buffer = newBuffer;
        }
        buffer[size++] = c;
    }
    buffer[size] = '\0';
    return buffer;
}

void findMostFrequentWord(const char* str) {
    int capacity = 10;
    char** words = malloc(capacity );//массив слов уникальных в строке
    int* counts = malloc(capacity );// кол-во каждого уникального слова

    int wordCount = 0; // kol vo slov v stroke

    for (int i = 0; str[i] != '\0'; ) {
        while (str[i] && isDelimiter(str[i])) i++;

        int start = i;
        while (str[i] && !isDelimiter(str[i])) i++;

        if (start < i) {
            int length = i - start;
            char* word = copyWord(&str[start], length); //передаем функции ссылку на первый элемент слова и длину этого слова

            int found = 0;
            for (int j = 0; j < wordCount; j++) { // проверяем есть ли текущее слово в проверенных словах
                if (compareWords(words[j], word)) {
                    counts[j]++; //если есть то в счетчик уникальных слов добавляем единицу на место j
                    found = 1; // ставим флаг на найдено
                    break;
                }
            }

            if (!found) { //если не найдено
                if (wordCount >= capacity) {  // увеличиваем если нужно массивы
                    capacity *= 2;
                    char** newWords = realloc(words, capacity);
                    int* newCounts = realloc(counts, capacity);
                    words = newWords;
                    counts = newCounts;
                }
                words[wordCount] = word;//записываем слово в ункиальные слова
                counts[wordCount++] = 1; // устанавлиаем найденное слово первое что оно найдено и оно пока одно
            } else {
                free(word);
            }
        }
    }

    int maxIndex = 0; // ищем максимально встреч слово
    for (int i = 1; i < wordCount; i++) {
        if (counts[i] > counts[maxIndex]) maxIndex = i;
    }

    if (wordCount > 0) {
        printf("Most frequent word: '%s'\nOccurrences: %d\n", words[maxIndex], counts[maxIndex]);
    } else {
        printf("No words found.\n");
    }

    for (int i = 0; i < wordCount; i++) free(words[i]);
    free(words);
    free(counts);
}

int main() {
    printf("Enter a string:\n");
    char* input = readLine();

    findMostFrequentWord(input);
    free(input);
    return 0;
}
