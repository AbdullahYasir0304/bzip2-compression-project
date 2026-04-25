#include <stdlib.h>
#include <string.h>
#include "../include/bwt.h"
#include <stdio.h>

typedef struct {
    char *rotation;
    int index;
} Rotation;

int compare(const void *a, const void *b) {
    return strcmp(((Rotation *)a)->rotation,
                  ((Rotation *)b)->rotation);
}

void bwt_encode(unsigned char *input, size_t len,
                unsigned char *output, int *primary_index) {

    Rotation *rotations = malloc(len * sizeof(Rotation));

    for (size_t i = 0; i < len; i++) {
        rotations[i].rotation = malloc(len + 1);

        for (size_t j = 0; j < len; j++) {
            rotations[i].rotation[j] = input[(i + j) % len];
        }

        rotations[i].rotation[len] = '\0';
        rotations[i].index = i;
    }

    qsort(rotations, len, sizeof(Rotation), compare);

    for (size_t i = 0; i < len; i++) {
        output[i] = rotations[i].rotation[len - 1];

        if (rotations[i].index == 0) {
            *primary_index = i;
        }
    }

    for (size_t i = 0; i < len; i++) {
        free(rotations[i].rotation);
    }

    free(rotations);
}

void bwt_decode(unsigned char *input, size_t len,
                int primary_index, unsigned char *output) {

    int count[256] = {0};

    // Step 1: Count frequency
    for (size_t i = 0; i < len; i++) {
        count[input[i]]++;
    }

    // Step 2: Compute cumulative count
    int sum = 0;
    for (int i = 0; i < 256; i++) {
        int temp = count[i];
        count[i] = sum;
        sum += temp;
    }

    // Step 3: Build next array
    int *next = malloc(len * sizeof(int));

    for (size_t i = 0; i < len; i++) {
        next[count[input[i]]] = i;
        count[input[i]]++;
    }

    // Step 4: Reconstruct ORIGINAL (correct way)
    int idx = primary_index;

    for (size_t i = 0; i < len; i++) {
        idx = next[idx];
        output[i] = input[idx];
    }

    free(next);
}