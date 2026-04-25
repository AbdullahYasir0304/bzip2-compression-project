#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "../include/huffman.h"

Node* create_node(int value, int freq) {
    Node* node = malloc(sizeof(Node));
    node->value = value;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

// Build Huffman tree (same as before)
Node* build_huffman_tree(int *data, size_t len) {
    int freq[256] = {0};

    for (size_t i = 0; i < len; i++) {
        freq[data[i]]++;
    }

    Node* nodes[256];
    int count = 0;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            nodes[count++] = create_node(i, freq[i]);
        }
    }

    while (count > 1) {
        int min1 = 0, min2 = 1;

        if (nodes[min2]->freq < nodes[min1]->freq) {
            int temp = min1;
            min1 = min2;
            min2 = temp;
        }

        for (int i = 2; i < count; i++) {
            if (nodes[i]->freq < nodes[min1]->freq) {
                min2 = min1;
                min1 = i;
            } else if (nodes[i]->freq < nodes[min2]->freq) {
                min2 = i;
            }
        }

        Node* left = nodes[min1];
        Node* right = nodes[min2];

        Node* merged = create_node(-1, left->freq + right->freq);
        merged->left = left;
        merged->right = right;

        nodes[min1] = merged;
        nodes[min2] = nodes[count - 1];
        count--;
    }

    return nodes[0];
}

// STEP 1: Get code lengths
void get_code_lengths(Node *root, int depth, unsigned char lengths[256]) {
    if (!root) return;

    if (!root->left && !root->right) {
        lengths[root->value] = depth;
        return;
    }

    get_code_lengths(root->left, depth + 1, lengths);
    get_code_lengths(root->right, depth + 1, lengths);
}

// STEP 2: Generate canonical codes
void generate_canonical_codes(unsigned char lengths[256],
                              HuffmanCode codes[256]) {

    int symbols[256];
    int count = 0;

    for (int i = 0; i < 256; i++) {
        if (lengths[i] > 0) {
            symbols[count++] = i;
        }
    }

    // Sort by length, then symbol
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (lengths[symbols[i]] > lengths[symbols[j]] ||
               (lengths[symbols[i]] == lengths[symbols[j]] && symbols[i] > symbols[j])) {

                int temp = symbols[i];
                symbols[i] = symbols[j];
                symbols[j] = temp;
            }
        }
    }

    unsigned short code = 0;
    int prev_len = 0;

    for (int i = 0; i < count; i++) {
        int sym = symbols[i];
        int len = lengths[sym];

        code <<= (len - prev_len);

        codes[sym].code = code;
        codes[sym].length = len;

        code++;
        prev_len = len;
    }
}

// STEP 3: Encode using canonical codes
void huffman_encode(int *input, size_t len,
                    HuffmanCode codes[256],
                    char *output,
                    size_t *out_len) {

    size_t j = 0;

    for (size_t i = 0; i < len; i++) {
        int sym = input[i];

        for (int b = codes[sym].length - 1; b >= 0; b--) {
            output[j++] = ((codes[sym].code >> b) & 1) + '0';
        }
    }

    output[j] = '\0';
    *out_len = j;
}

// STEP 4: Decode WITHOUT tree
void huffman_decode(char *input,
                    size_t len,
                    HuffmanCode codes[256],
                    int *output,
                    size_t *out_len) {

    size_t j = 0;
    unsigned int current = 0;
    int bits = 0;

    for (size_t i = 0; i < len; i++) {
        current = (current << 1) | (input[i] - '0');
        bits++;

        for (int s = 0; s < 256; s++) {
            if (codes[s].length == bits && codes[s].code == current) {
                output[j++] = s;
                current = 0;
                bits = 0;
                break;
            }
        }
    }

    *out_len = j;
}

// STEP 5: Write header (code lengths)
void write_header(unsigned char lengths[256], FILE *out) {
    fwrite(lengths, sizeof(unsigned char), 256, out);
}

// STEP 6: Read header
void read_header(unsigned char lengths[256], FILE *in) {
    fread(lengths, sizeof(unsigned char), 256, in);
}