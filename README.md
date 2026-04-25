# BZip2 Compression Project (C Implementation)

## 📌 Overview

This project implements a simplified version of the **BZip2 compression algorithm** using multiple transformation stages. It demonstrates how modern compression systems work by combining several algorithms into a pipeline.

The system supports:

* Full compression (encoding)
* Full decompression (decoding)
* Multi-block file processing
* Canonical Huffman coding (efficient and industry-standard)

---

## 🧠 Key Concept

Compression is not done using a single algorithm. Instead, this project uses a **pipeline of transformations**, where each stage prepares data for the next stage.

---

## 🔁 Compression Pipeline

```
Input File (input.txt)
        ↓
Block Division
        ↓
RLE-1 (Run-Length Encoding)
        ↓
BWT (Burrows-Wheeler Transform)
        ↓
MTF (Move-To-Front Encoding)
        ↓
RLE-2 (Run-Length Encoding on numbers)
        ↓
Canonical Huffman Coding
        ↓
Compressed File (compressed.bin)
```

---

## 🔁 Decompression Pipeline

```
compressed.bin
        ↓
Huffman Decode
        ↓
RLE-2 Decode
        ↓
MTF Decode
        ↓
BWT Decode
        ↓
RLE-1 Decode
        ↓
Original Data Restored
```

---

## 📥 Input

* File: `input.txt`
* Type: Plain text (ASCII)
* Example:

```
This is a simple test file. This file is used to test compression algorithms.
```

---

## 📤 Output

1. **compressed.bin**

   * Binary file containing compressed data
   * Includes metadata + encoded data

2. **Terminal Output**

   * Displays:

     * Compressed bitstream (per block)
     * Decoded output (verification)

---

## 📦 File Structure of compressed.bin

Each block stores:

```
[rle1_len]
[primary_index]
[256 code lengths (canonical Huffman header)]
[huffman_data_length]
[huffman_encoded_data]
```

---

## 📂 Project Structure

```
bzip2_project/
│
├── src/
│   ├── main.c          → Controls entire pipeline
│   ├── block.c         → File reading & block division
│   ├── rle.c           → RLE-1 and RLE-2 encoding/decoding
│   ├── bwt.c           → Burrows-Wheeler Transform
│   ├── mtf.c           → Move-To-Front encoding/decoding
│   ├── huffman.c       → Canonical Huffman implementation
│
├── include/
│   ├── *.h             → Header files (function declarations)
│
├── input.txt           → Input file
├── compressed.bin      → Output file (generated)
├── Makefile            → Build & run automation
├── README.md
```

---

## ⚙️ How to Run

### ✅ Using Makefile (Recommended)

```
make
```

This will:

* Compile the project
* Run the program automatically

---

### ⚠️ If Make is not available

```
gcc src/main.c src/block.c src/rle.c src/bwt.c src/mtf.c src/huffman.c -Iinclude -o app.exe -mconsole
app.exe
```

---

## 🧪 Expected Output

```
Total Blocks: 2

--- Processing Block 0 ---
Compressed Block 0:
101010101...

Decoded Block 0:
This is a simple test file...

--- Processing Block 1 ---
Compressed Block 1:
101010...

Decoded Block 1:
 when patterns repeat.
```

---

## 🧠 Algorithms Used

### 🔹 RLE-1 (Run-Length Encoding)

Compresses repeated characters.

```
AAAA → (4, A)
```

---

### 🔹 BWT (Burrows-Wheeler Transform)

Rearranges data to group similar characters together, improving compression efficiency.

---

### 🔹 MTF (Move-To-Front)

Converts characters into small integers (mostly zeros).

---

### 🔹 RLE-2

Compresses repeated numbers (especially zeros after MTF).

---

### 🔹 Canonical Huffman Coding

* Uses code lengths instead of storing full tree
* Efficient storage
* Faster decoding
* Industry-standard approach

---

## 🎯 Features

* ✔ Multi-block processing
* ✔ Full encode + decode pipeline
* ✔ Canonical Huffman (advanced feature)
* ✔ Binary file output
* ✔ Lossless compression
* ✔ Modular design

---

## 🧠 Key Learning Outcomes

* Understanding multi-stage compression systems
* Implementing BWT and its inverse
* Designing canonical Huffman coding
* Working with binary file I/O
* Modular C programming

---

## ⚠️ Notes

* Fixed-size buffers are used for simplicity
* Huffman output is stored as a bit-string (not bit-packed)
* Optimizations (bit-level compression, dynamic memory) can be added

---

## 🎓 Viva Explanation (Short)

This project divides the input file into blocks and processes each block through RLE, BWT, MTF, RLE, and canonical Huffman coding to compress it. The compressed data along with metadata is stored in a binary file. During decompression, the reverse pipeline is applied to reconstruct the original data exactly.

---

## 👨‍💻 Author

**Abdullah Yasir**

---

## 🚀 Final Status

✔ Fully functional
✔ Matches project specification
✔ Includes canonical Huffman coding
✔ Ready for evaluation

---
