#include <stdio.h>
#include <stdlib.h>
#include "../include/block.h"

BlockManager *divide_into_blocks(const char *filename, size_t block_size) {
    FILE *file = fopen(filename, "rb");
    if (!file) return NULL;

    BlockManager *manager = malloc(sizeof(BlockManager));
    manager->blocks = NULL;
    manager->num_blocks = 0;
    manager->block_size = block_size;

    while (1) {
        unsigned char *buffer = malloc(block_size);
        size_t read = fread(buffer, 1, block_size, file);

        if (read == 0) {
            free(buffer);
            break;
        }

        manager->blocks = realloc(manager->blocks, 
            (manager->num_blocks + 1) * sizeof(Block));

        manager->blocks[manager->num_blocks].data = buffer;
        manager->blocks[manager->num_blocks].size = read;
        manager->blocks[manager->num_blocks].original_size = read;

        manager->num_blocks++;
    }

    fclose(file);
    return manager;
}

void free_block_manager(BlockManager *manager) {
    for (int i = 0; i < manager->num_blocks; i++) {
        free(manager->blocks[i].data);
    }
    free(manager->blocks);
    free(manager);
}