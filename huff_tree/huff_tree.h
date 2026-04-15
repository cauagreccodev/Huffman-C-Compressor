#ifndef HUFF_TREE_H
#define HUFF_TREE_H
#include <stdint.h> //importacao da biblioteca stdint

typedef uint8_t byte; //fazer com que aloque 8 bits apenas para 1 byte

typedef struct NodeTree{
    byte character;
    unsigned int freq;
    struct NodeTree *right;
    struct NodeTree *left;
} NodeTree; //em huffman sera um node pai e a frequencia sera a soma dos dois filhos

NodeTree *create_tree(byte c, int freq);  //byte no lugar do char

int empty_tree(NodeTree *root);

NodeTree *join_nodes(NodeTree *v1, NodeTree *v2); //preciso dos dois valores para o pai (soma dos dois valores)

void travel_tree(NodeTree *node,char dictionary[256][256], char *path, int depth);

void free_tree(NodeTree *f);

#endif
