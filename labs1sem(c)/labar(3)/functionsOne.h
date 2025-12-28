#include <stdio.h>

void print_two_oldest_bits() {
    int num;
    printf("Введите число: ");
    num = correct_choice(num);
    struct BitField {
        unsigned int high_bit : 1;   // Старший бит
        unsigned int second_bit : 1; // Второй старший бит
        unsigned int reserved : 30;   // Остальные 30 бит (неиспользуемые)
    };

    struct BitField bits;
    unsigned int high_bits = num >> (sizeof(num) * 8 - 2);

    // Заполняем битовое поле
    bits.high_bit = (high_bits & 2) >> 1; // Старший бит
    bits.second_bit = high_bits & 1;      // Второй старший бит

    printf("Два старших бита: %d%d\n", bits.high_bit, bits.second_bit);
}
