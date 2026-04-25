# BZip2 Compression Project

## Overview
This project implements a simplified version of the BZip2 compression algorithm using multiple stages.

## Features
- Block-based file processing
- Run-Length Encoding (RLE-1 and RLE-2)
- Burrows-Wheeler Transform (BWT)
- Move-To-Front (MTF)
- Canonical Huffman Coding
- Full encoding and decoding pipeline

## Pipeline
Encoding:
Input → Block → RLE-1 → BWT → MTF → RLE-2 → Huffman → compressed.bin

Decoding:
compressed.bin → Huffman → RLE-2 → MTF → BWT → RLE-1 → original data

## How to Run

### Compile:
```bash
gcc src/main.c src/block.c src/rle.c src/bwt.c src/mtf.c src/huffman.c -Iinclude -o app.exe -mconsole