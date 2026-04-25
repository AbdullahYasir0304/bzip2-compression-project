#include "../include/mtf.h"

void mtf_encode(unsigned char *input, size_t len,
                int *output) {

    unsigned char table[256];

    // Initialize table
    for (int i = 0; i < 256; i++) {
        table[i] = i;
    }

    for (size_t i = 0; i < len; i++) {
        unsigned char c = input[i];
        int index = 0;

        // Find index
        while (table[index] != c) {
            index++;
        }

        output[i] = index;

        // Move to front
        for (int j = index; j > 0; j--) {
            table[j] = table[j - 1];
        }

        table[0] = c;
    }
}

void mtf_decode(int *input, size_t len,
                unsigned char *output) {

    unsigned char table[256];

    for (int i = 0; i < 256; i++) {
        table[i] = i;
    }

    for (size_t i = 0; i < len; i++) {
        int index = input[i];
        unsigned char c = table[index];

        output[i] = c;

        // Move to front
        for (int j = index; j > 0; j--) {
            table[j] = table[j - 1];
        }

        table[0] = c;
    }
}