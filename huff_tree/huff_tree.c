#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huff_tree.h"

NodeTree *create_tree(byte c, int freq){
    NodeTree *new_node = (NodeTree*) malloc (sizeof(NodeTree));
    if(new_node == NULL){
        return NULL;
    }
    new_node->character = c;
    new_node->freq = freq;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

int empty_tree(NodeTree *root){
    if(root == NULL)
        return 1;
    else
        return 0;
}

NodeTree *join_nodes(NodeTree *s1,NodeTree *s2){ // '*' para passar um caractere falso
    NodeTree *father = create_tree('*',s1->freq + s2->freq); // a soma da frequencia dos filhos s1 e s2 e a frequencia do node pai father
    father->left = s1;                                                      
    father->right = s2;
    return father;
}

void travel_tree(NodeTree *node,char dictionary[256][256], char *path, int depth){ //path caminho e depth profundidade
    if(node->left == NULL && node->right == NULL){
        path[depth] = '\0'; //coloca o ponto final da string
        strcpy(dictionary[node->character],path); //salva a copia no dicionario
        return; //return para fechar a funcao
    }    
    path[depth] = '0';
    travel_tree(node->left, dictionary, path, depth + 1); //locomove o 0 a esquerda, segue o caminho descendo pela profundidade da arvore

    path[depth] = '1';
    travel_tree(node->right, dictionary, path, depth + 1); //locomeve o 1 a direita, segue o caminho descendo pela profuncidade da arvore
}

void free_tree(NodeTree *f){
    if(f == NULL){ 
        return; //se chegar no fundo volta
    }
    free_tree(f->left); //percorre todo o lado esquerdo
    
    free_tree(f->right); //percorre todo o lado direito
    
    free(f); //liberado todos os filhos? se apague
} //obs: o pai sempre congela e desce para o filho, descongelando apenas quando o filho deixar de executar algo e o pai executar