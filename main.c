#include <stdio.h>
#include <stdlib.h>
#include "queue/queue.h"
#include "huff_tree/huff_tree.h"
#include "accumulator/accumulator.h"

int main(){    
    int opt = 0;

    while(opt != 4){
        printf("Welcome to the Huffman C Compressor!!! \n");
        printf("[1] Compact [2] Decompact [3] Remove Files [4] Close Program\n");
        printf("Digit your option: ");
        scanf("%d",&opt);

        int frequencys[256] = {0}; //zerar o array com as chaves {0} para evitar bugs
        FILE *archive = fopen("text.txt","r"); //abrir o txt e fazer o r(read)
        int letter = fgetc(archive);  //fget para "pegar" a letra do arquivo
        
        while(letter != EOF){ //End of FILE
            frequencys[letter]++;  //pula para proxima letra
            letter = fgetc(archive);
        } 
        
        //transcricao para binario

        Queue *q = create_queue(256);  //256 caracteres possiveis
        
        for(int i = 0;i < 256; i++){ //laco para transformar os elementos da fila em tipo NodeTree
            if(frequencys[i] > 0){
                NodeTree *leaf = create_tree(i,frequencys[i]); //transformar cada um em node folha na fila
                enqueue(q,leaf); //enfileirar de volta
            }
        }

        NodeTree *s1;
        NodeTree *s2;
        NodeTree *f;
        while(q->size > 1){ //enquanto ainda tiverem 2 pares continue executando ate ficar apenas 1 que sera a raiz da nossa arvore completa
            s1 = dequeue(q); //o primeiro filho sera o de menor frequencia, ja aproveita e desenfileira direto
            s2 = dequeue(q); //o segundo filho sera o de segunda menor frequencia
            f = join_nodes(s1,s2); //determinar o pai la de cima (soma das duas frequencias)
            enqueue(q, f); //enfileirar o father para a queue 
        }
        
        //percorrer a arvore

        NodeTree *root = dequeue(q);
        char dictionary[256][256]; //a maneira mais facil e segura para um dicionario em c e uma matriz bidimensinal
        char path[256];
        int depth;
        free_queue(q);
        
        travel_tree(root,dictionary,path,0);
        
        /* codigo teste para testar a estrutura de dados e algoritmo e mostrar os codigos de huff dos caracteres
        for(int i=0; i < 256; i++){
            if(frequencys[i] > 0)
                printf("Letter: %c, %s\n",i,dictionary[i]);
        }
        */
        
        //Compactar
        
        FILE *compressed; 
        rewind(archive);
        
        if(opt == 1){
            compressed = fopen("compressed.huff","w");
            rewind(archive);
            printf("Compacting...\n");
            Accumulator acc; //sem ponteiro pois nao estamos mexendo com malloc, com malloc aponta errado na memoria
            acc.bits = 0;
            acc.buffer = 0;
            int letter; //pegar as letras para compactar
            while((letter = fgetc(archive)) != EOF){ //ja coloca o primeiro elemento dentro do while
                char *codePath = dictionary[letter];
                for(int i = 0; codePath[i] != '\0'; i++){ //'\0' final terminator: o que determina o final de uma string, ou seja, inicie no primeiro caractere e termine no final de cada palavra
                    char text_bit = codePath[i];
                    int real_bit = text_bit - 48; //caractere '0' vale 48 na memoria e caractere '1' vale 49, assim transformando caractere em numero
                    insert_bit(&acc,real_bit,compressed); //EMPACOTA! &: endereco da memoria de acc
                }
            }
            while(acc.bits > 0){ //verifica se sobrou algo la dentro do arquivo
                insert_bit(&acc,0, compressed);
            }
            fclose(compressed); //cria o arquivo .huff
            printf("Compacting SUCCESS!!!\n");
        }

        //Descompactar

        else if(opt == 2){
            printf("Decompacting...\n");
            compressed = fopen("compressed.huff","r");
            FILE *decompressed = fopen("decompressed.txt","w");
            int letterDecompressed; //letra que iremos descompactar
            NodeTree *branch = root; //ponteiro auxiliar que funciona como galho(branch) que ira percorrer a arvore
            
            while ((letterDecompressed = fgetc(compressed)) != EOF){ 
                for(int i = 0; i < 8; i++){
                    int bit_atual = (letterDecompressed >> (7 - i)) & 1; //metodo para pegar um bit isolado(7-0 primeiro bit, 7-1 segundo bit)
                    if(bit_atual == 0){ 
                        branch = branch->left;
                    }
                    if(bit_atual == 1){
                        branch = branch->right;
                    }
                    if(branch->left == NULL && branch->right == NULL){
                        fprintf(decompressed, "%c", branch->character); //escreve o caractere feito juntando bits para o decompressed.txt
                        branch = root; //volta pro comeco da arvore
                    }
                }
                }
            fclose(decompressed); //cria o .txt descompactado
            fclose(compressed); //fechar o compressed
            printf("File Decompacting SUCCESS!!!\n");
        }

        //Remover os arquivos criados

        else if(opt == 3){
            int removeOpt = 0;
            while(removeOpt != 3){
                printf("Select the FILE to remove\n");
                printf("[1] compressed.huff [2] decompressed.txt [3] Voltar\n");
                printf("Digite your option: ");
                scanf("%d",&removeOpt);
                
                if(removeOpt == 1){
                    if(remove("compressed.huff") == 0)
                        printf("compressed.huff REMOVED!!!\n");
                    else
                        printf("No such file or directory...\n");
                }
                else if(removeOpt == 2){
                    if(remove("decompressed.txt") == 0)
                        printf("decompressed.txt REMOVED!!!\n");
                    else
                        printf("No such file or directory...\n");
                }
                else if(removeOpt == 3){
                    printf("Returning...\n");
                }
                else{
                    printf("INVALID ANSWER!!! TRY AGAIN\n");
                }
            }
        }
        
        else if(opt == 4){
            printf("Exiting program...\n");
        }

        else{
            printf("INVALID ANSWER!!! TRY AGAIN\n");
        }
    free_tree(root); //liberar a arvore
    fclose(archive); //evitar memoria invisivel
    }
    return 0;
}