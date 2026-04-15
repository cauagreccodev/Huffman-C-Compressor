#ifndef ACCUMULATOR_H //acumulador de bits para juntar os bits até formar o byte
#define ACCUMULATOR_H

#include <stdio.h> //stdio.h para FILE
#include <stdint.h> //stdint ja diz que vamos usar tipos de tamanho fixo, entao nao precisaremos de um .h para definir os tipos do vs code

typedef uint8_t byte; //o uint8 garante ao compilador que a "caixinha" tenha exatamente 8 bits de tamanho, funcionando em qualquer sistema operacional

typedef struct {
    int bits;
    byte buffer; //os 8 bits irao para o buffer
} Accumulator;

int insert_bit(Accumulator *accumulator, int bit, FILE *arquivo); //FILE "cano" que conecta seu programa ao arquivo (ex: arquivo_compactado.bin)

int form_byte(Accumulator *accumulator, FILE *arquivo);

#endif