#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stddef.h>
#include <stdio.h>

/*
 * Canonical Huffman code representation
 */
typedef struct {
    unsigned short code;   // Huffman code
    unsigned char length;  // Code length in bits
} HuffmanCode;

/*
 * Huffman tree node (used only for building lengths)
 */
typedef struct Node {
    int value;
    int freq;
    struct Node *left;
    struct Node *right;
} Node;

/*
 * Build Huffman tree from data
 */
Node* build_huffman_tree(int *data, size_t len);

/*
 * Extract code lengths from tree
 */
void get_code_lengths(Node *root, int depth, unsigned char lengths[256]);

/*
 * Generate canonical Huffman codes
 */
void generate_canonical_codes(unsigned char lengths[256],
                              HuffmanCode codes[256]);

/*
 * Encode using canonical codes
 */
void huffman_encode(int *input, size_t len,
                    HuffmanCode codes[256],
                    char *output,
                    size_t *out_len);

/*
 * Decode using canonical codes (NO TREE)
 */
void huffman_decode(char *input,
                    size_t len,
                    HuffmanCode codes[256],
                    int *output,
                    size_t *out_len);

/*
 * Write code lengths to file (header)
 */
void write_header(unsigned char lengths[256], FILE *out);

/*
 * Read code lengths from file
 */
void read_header(unsigned char lengths[256], FILE *in);

#endif