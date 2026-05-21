#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue/queue.h"
#include "huff_tree/huff_tree.h"
#include "accumulator/accumulator.h"

int main(int argc, char *argv[]){ //aceitar argumentos no terminal
    if (argc < 2){
        printf("Error: No input file specified.\n\n");
        printf("How to use huffman: ./huffman <file_name>\n");
        return 1;
    }

    char *archive_name = argv[1]; //pega o nome com o que for colocar depois de .\huffman 
    FILE *archive = fopen(archive_name,"rb");
    
    if(archive == NULL){
        printf("ERROR: file not found, If the file name contains spaces, use double quotes (e.g., \"file name\").\n"); 
        return 1;
    }

    int opt = 0;
    char compacted_decompacted_FILES[256][256]; //vamos salvar os arquivos descompactados e descompactados em um array para remocao
    int count_files = 0; //contar os arquivos
    
    while(opt != 4){
        printf("Welcome to the Huffman C Compressor!!! \n");
        printf("[1] Compact [2] Decompact [3] Remove Files [4] Close Program\n");
        printf("Digit your option: ");
        if(scanf("%d",&opt) != 1){
            int c;
            while(c = getchar() != '\n' && c != EOF){}

            printf("INVALID ANSWER!!! TRY AGAIN\n");
            continue;
        }

        int frequencys[256] = {0}; //zerar o array com as chaves {0} para evitar bugs
        unsigned char buffer[4096]; //vamos utilizar para o caso de arquivos grandes como .mp4 e .mp3
        size_t read_bytes; //anotar quantos bytes vieram na pa
        
        rewind(archive); //rebobina para byte 0

        while((read_bytes = fread(buffer, 1, 4096, archive)) > 0){ //vamos fazer um fread para leitura de arquivos grandes
            for(int i = 0; i < read_bytes; i++){
                frequencys[buffer[i]]++;  //buffer vai pegar o byte ex: 'A' que vale 65.
            }                             //o frequencys usa o numero 65 para ir direto para a gaveta 65 da estante e o ++ pega 65 e soma 1
        }
        rewind(archive); //rebobinar e voltar para a primeira
        //transcricao para binario

        Queue *q = create_queue(512);  //maximo absoluto de nodes na arvore
        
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
        char *extension;

        if(opt == 1){
            compressed = fopen("compressed.huff","wb"); // uso do wb(write binary) para comprimir qualquer arquivo 
            extension = strrchr(archive_name, '.'); //guardar o nome do arquivo quando compactar para descompactarmos ele
            fprintf(compressed,"%s\n",extension); //imprimir a variavel extension
            rewind(archive);
            printf("Compacting...\n");
            Accumulator acc; //sem ponteiro pois nao estamos mexendo com malloc, com malloc aponta errado na memoria
            acc.bits = 0;
            acc.buffer = 0;
            int letter; //pegar as letras para compactar
            while((read_bytes = fread(buffer, 1, 4096, archive)) > 0){ //ja coloca o primeiro elemento dentro do while
                for(int i = 0; i < read_bytes; i++){
                    letter = buffer[i]; // pega a letra exata dentro como se fosse uma 'pá'
                    char *codePath = dictionary[letter]; //codePath guarda essa traducao temporariamente para que o j leia caractere caractere e transforme em bits reais
                    for(int j = 0; codePath[j] != '\0'; j++){ //'\0' final terminator: o que determina o final de uma string, ou seja, inicie no primeiro caractere e termine no final de cada palavra
                        char text_bit = codePath[j];
                        int real_bit = text_bit - 48; //caractere '0' vale 48 na memoria e caractere '1' vale 49, assim transformando caractere em numero
                        insert_bit(&acc, real_bit, compressed); //EMPACOTA! &: endereco da memoria de acc
                    }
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
            compressed = fopen("compressed.huff","rb");
            if(compressed == NULL){
                printf("No such file or directory...\n");
                continue;
            }
            char extension_backup[10];
            char new_name[256];
            fscanf(compressed,"%s", extension_backup); //fscanf ira recuperar o extension do compactar, recuperando se ele e .txt ou .mp4 por exemplo
            sprintf(new_name,"decompacted%s",extension_backup); //sprintf ira montar o nome do arquivo e recuperando ele
            
            fgetc(compressed);
            
            FILE *decompressed = fopen(new_name,"wb");
            int letterDecompressed; //letra que iremos descompactar
            NodeTree *branch = root; //ponteiro auxiliar que funciona como galho(branch) que ira percorrer a arvore
            
            while ((read_bytes = fread(buffer,1,4096,compressed)) > 0){ 
                for(int i = 0; i < read_bytes; i++){
                    letterDecompressed = buffer[i];
                
                    for(int j = 0; j < 8; j++){
                        int bit_atual = (letterDecompressed >> (7 - j)) & 1; //metodo para pegar um bit isolado(7-0 primeiro bit, 7-1 segundo bit)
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
            }
            fclose(decompressed); //cria o .txt descompactado
            fclose(compressed); //fechar o compressed
            printf("File Decompacting SUCCESS!!!\n");
        }

        //Remover os arquivos criados

        else if(opt == 3){
            int removeOpt = 0;
            while(removeOpt != 3){
                char name_to_remove[256];
                char *exit = strrchr(archive_name,'.');
                sprintf(name_to_remove,"decompacted%s",exit);

                printf("Select the FILE to remove\n");
                printf("[1] compressed.huff [2] %s [3] Voltar\n",name_to_remove);
                printf("Digit your option: ");
                if(scanf("%d",&removeOpt) != 1){
                    int c;
                    while(c = getchar() != '\n' && c != EOF){}

                    printf("INVALID ANSWER!!! TRY AGAIN\n");
                    continue;
                }
                if(removeOpt == 1){
                    if(remove("compressed.huff") == 0)
                        printf("compressed.huff REMOVED!!!\n");
                    else
                        printf("No such file or directory...\n");
                }
                else if(removeOpt == 2){
                    if(remove(name_to_remove) == 0)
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
    }

    fclose(archive); //evitar memoria invisivel
    return 0;
}