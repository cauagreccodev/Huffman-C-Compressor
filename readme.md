# Huffman C Compressor

## About the Project
This project is a command-line application developed in C that implements the Huffman Coding algorithm for text file compression and decompression.

It was developed as an academic project to explore advanced data structures, specifically Binary Trees and Priority Queues, as well as dynamic memory allocation and file handling in C.

## Features
- Compression: Reads a standard text file, calculates character frequencies, builds a Huffman Tree, and generates a compressed sequence.
- Decompression: Traverses the generated Huffman Tree to translate the encoded sequence back into the original text format.
- Interactive Menu: Terminal-based UI allowing users to easily navigate through the compression, decompression, and cleanup processes.
- Workspace Cleanup: Built-in utility to safely remove generated output files directly from the application menu.
- Safe Memory Management: Implements manual memory deallocation using post-order tree traversal to prevent memory leaks and segmentation faults.

## Core Concepts & Data Structures
To build this application without relying on external libraries, the following structures were implemented from scratch:
- Priority Queue: Manages characters based on their frequency to structure the tree.
- Binary Tree: The core Huffman Tree built dynamically by joining nodes based on weighted frequencies.
- Bit Accumulator: Custom logic designed to handle bitwise operations (shifting and masking) for byte-level file writing.
- Post-order Recursion: Utilized to safely dismantle the tree and free memory from the leaf nodes up to the root.

## How to Build and Run

1. Clone this repository to your local machine.
2. Ensure you have a standard C compiler installed (e.g., GCC or MinGW).
3. Open your terminal in the root project directory and compile the program using the following command:
   
   gcc main.c huff_tree/huff_tree.c queue/queue.c accumulator/accumulator.c -o huffman

4. Create a file named text.txt in the same directory and add some sample text to it.
5. Run the executable depending on your Operating System:

   ./huffman <file_name>

   Example:

   ./huffman text.txt

   IMPORTANT: If the file name contains spaces, you must use double quotes around it.
   
   Example: ./huffman "Cauã Grecco.pdf"

6. Follow the on-screen interactive menu to test the functionalities.

## Project Structure
- main.c: Main entry point and user interface logic.
- huff_tree/: Contains the structures and functions for tree creation, node joining, and memory cleanup.
- queue/: Implementation of the priority queue for optimal node sorting.
- accumulator/: Logic for bitwise data manipulation.

## Author
Cauã
Information Systems Student at PUC Campinas.