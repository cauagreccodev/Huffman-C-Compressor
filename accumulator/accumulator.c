#include <stdio.h>
#include "accumulator.h"

int insert_bit(Accumulator *accumulator, int bit, FILE *arquivo){
    
    accumulator->buffer = (accumulator->buffer << 1) | bit;
    accumulator->bits += 1;
    
    if(accumulator->bits == 8)
    return form_byte(accumulator, arquivo);

    else
    return 1;
}

int form_byte(Accumulator *accumulator, FILE *arquivo){ //atua sozinho debaixo dos panos
    fputc(accumulator->buffer, arquivo);
    accumulator->bits = 0;
    accumulator->buffer = 0;
    return 1;
}