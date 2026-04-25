#include "../include/rle.h"

void rle1_encode(unsigned char *input, size_t len,
                 unsigned char *output, size_t *out_len) {

    size_t j = 0;

    for (size_t i = 0; i < len; i++) {
        unsigned char current = input[i];
        int count = 1;

        while (i + 1 < len && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        output[j++] = count;
        output[j++] = current;
    }

    *out_len = j;
}

void rle1_decode(unsigned char *input, size_t len,
                 unsigned char *output, size_t *out_len) {

    size_t j = 0;

    for (size_t i = 0; i < len; i += 2) {
        int count = input[i];
        unsigned char value = input[i + 1];

        for (int k = 0; k < count; k++) {
            output[j++] = value;
        }
    }

    *out_len = j;
}

void rle2_encode(int *input, size_t len,
                 int *output, size_t *out_len) {

    size_t j = 0;

    for (size_t i = 0; i < len; i++) {
        int current = input[i];
        int count = 1;

        while (i + 1 < len && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        output[j++] = count;
        output[j++] = current;
    }

    *out_len = j;
}

void rle2_decode(int *input, size_t len,
                 int *output, size_t *out_len) {

    size_t j = 0;

    for (size_t i = 0; i < len; i += 2) {
        int count = input[i];
        int value = input[i + 1];

        for (int k = 0; k < count; k++) {
            output[j++] = value;
        }
    }

    *out_len = j;
}