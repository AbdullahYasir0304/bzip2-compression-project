// #include <stdio.h>
// #include "../include/block.h"
// #include "../include/rle.h"
// #include "../include/bwt.h"
// #include "../include/mtf.h"
// #include "../include/huffman.h"

// int main() {
//     BlockManager *manager = divide_into_blocks("input.txt", 100);

//     if (!manager) {
//         printf("Error loading file\n");
//         return 1;
//     }

//     printf("Total Blocks: %d\n", manager->num_blocks);

//     for (int i = 0; i < manager->num_blocks; i++) {
//         printf("Block %d size: %zu\n", i, manager->blocks[i].size);
//     }

//     unsigned char output[1000];
//     size_t out_len;

//     rle1_encode(manager->blocks[0].data,
//                 manager->blocks[0].size,
//                 output, &out_len);

//     printf("RLE Output Size: %zu\n", out_len);

//     printf("RLE Data: ");
//     for (size_t i = 0; i < out_len; i++) {
//         printf("%d ", output[i]);
//     }
//     printf("\n");

//     unsigned char bwt_output[1000];
//     int primary_index;

//     bwt_encode(manager->blocks[0].data,
//             manager->blocks[0].size,
//             bwt_output,
//             &primary_index);

//     printf("BWT Output: ");
//     for (size_t i = 0; i < manager->blocks[0].size; i++) {
//         printf("%c ", bwt_output[i]);
//     }
//     printf("\n");

//     printf("Primary Index: %d\n", primary_index);

//     unsigned char decoded[1000];

//     bwt_decode(bwt_output,
//             manager->blocks[0].size,
//             primary_index,
//             decoded);

//     printf("Decoded BWT: ");
//     for (size_t i = 0; i < manager->blocks[0].size; i++) {
//         printf("%c ", decoded[i]);
//     }
//     printf("\n");

//     int mtf_output[1000];

//     mtf_encode(bwt_output,
//             manager->blocks[0].size,
//             mtf_output);

//     printf("MTF Output: ");
//     for (size_t i = 0; i < manager->blocks[0].size; i++) {
//         printf("%d ", mtf_output[i]);
//     }
//     printf("\n");

//     unsigned char mtf_decoded[1000];

//     mtf_decode(mtf_output,
//             manager->blocks[0].size,
//             mtf_decoded);

//     printf("MTF Decoded: ");
//     for (size_t i = 0; i < manager->blocks[0].size; i++) {
//         printf("%c ", mtf_decoded[i]);
//     }
//     printf("\n");

//     int rle2_output[1000];
//     size_t rle2_len;

//     rle2_encode(mtf_output,
//                 manager->blocks[0].size,
//                 rle2_output,
//                 &rle2_len);

//     printf("RLE-2 Output: ");
//     for (size_t i = 0; i < rle2_len; i++) {
//         printf("%d ", rle2_output[i]);
//     }
//     printf("\n");

//     int rle2_decoded[1000];
//     size_t decoded_len;

//     rle2_decode(rle2_output,
//                 rle2_len,
//                 rle2_decoded,
//                 &decoded_len);

//     printf("RLE-2 Decoded: ");
//     for (size_t i = 0; i < decoded_len; i++) {
//         printf("%d ", rle2_decoded[i]);
//     }
//     printf("\n");

//     unsigned char rle1_decoded[1000];
//     size_t rle1_len;

//     rle1_decode(output, out_len, rle1_decoded, &rle1_len);

//     printf("RLE-1 Decoded: ");
//     for (size_t i = 0; i < rle1_len; i++) {
//         printf("%c ", rle1_decoded[i]);
//     }
//     printf("\n");

//     char huffman_output[5000];

//     huffman_encode(rle2_output, rle2_len, huffman_output);

//     printf("Huffman Encoded: %s\n", huffman_output);

//     free_block_manager(manager);
//     return 0;
// }
#include <stdio.h>
#include <string.h>
#include "../include/block.h"
#include "../include/rle.h"
#include "../include/bwt.h"
#include "../include/mtf.h"
#include "../include/huffman.h"

int main() {

    FILE *out = fopen("compressed.bin", "wb");
    if (!out) {
        printf("Error opening output file\n");
        return 1;
    }

    BlockManager *manager = divide_into_blocks("input.txt", 100);

    if (!manager) {
        printf("Error loading file\n");
        return 1;
    }

    printf("Total Blocks: %d\n", manager->num_blocks);

    for (int b = 0; b < manager->num_blocks; b++) {

        printf("\n--- Processing Block %d ---\n", b);

        Block block = manager->blocks[b];

        // ================= RLE-1 =================
        unsigned char rle1_out[1000];
        size_t rle1_len;

        rle1_encode(block.data, block.size, rle1_out, &rle1_len);

        // ================= BWT =================
        unsigned char bwt_out[1000];
        int primary_index;

        bwt_encode(rle1_out, rle1_len, bwt_out, &primary_index);

        // ================= MTF =================
        int mtf_out[1000];
        mtf_encode(bwt_out, rle1_len, mtf_out);

        // ================= RLE-2 =================
        int rle2_out[1000];
        size_t rle2_len;

        rle2_encode(mtf_out, rle1_len, rle2_out, &rle2_len);

        // ================= CANONICAL HUFFMAN =================
        Node *root = build_huffman_tree(rle2_out, rle2_len);

        unsigned char lengths[256] = {0};
        HuffmanCode codes[256] = {0};

        get_code_lengths(root, 0, lengths);
        generate_canonical_codes(lengths, codes);

        char huff_out[5000];
        size_t huff_len;

        huffman_encode(rle2_out, rle2_len, codes, huff_out, &huff_len);

        printf("Compressed Block %d:\n%s\n", b, huff_out);

        // ================= WRITE TO FILE =================
        fwrite(&rle1_len, sizeof(size_t), 1, out);
        fwrite(&primary_index, sizeof(int), 1, out);

        // Write canonical header
        write_header(lengths, out);

        fwrite(&huff_len, sizeof(size_t), 1, out);
        fwrite(huff_out, sizeof(char), huff_len, out);

        // ================= DECODE PIPELINE =================

        // Rebuild codes from lengths (NO TREE USED)
        HuffmanCode decode_codes[256] = {0};
        generate_canonical_codes(lengths, decode_codes);

        int huff_decoded[1000];
        size_t decoded_len;

        huffman_decode(huff_out, huff_len, decode_codes, huff_decoded, &decoded_len);

        int rle2_decoded[1000];
        size_t rle2_dec_len;

        rle2_decode(huff_decoded, decoded_len, rle2_decoded, &rle2_dec_len);

        unsigned char mtf_decoded[1000];
        mtf_decode(rle2_decoded, rle2_dec_len, mtf_decoded);

        unsigned char bwt_decoded[1000];
        bwt_decode(mtf_decoded, rle1_len, primary_index, bwt_decoded);

        unsigned char final_output[1000];
        size_t final_len;

        rle1_decode(bwt_decoded, rle1_len, final_output, &final_len);

        printf("Decoded Block %d:\n", b);
        for (size_t i = 0; i < final_len; i++) {
            printf("%c ", final_output[i]);
        }
        printf("\n");
    }

    fclose(out);
    free_block_manager(manager);
    return 0;
}