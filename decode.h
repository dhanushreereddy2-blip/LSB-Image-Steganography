#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"  //user defined types

typedef struct _DecodeInfo
{ 
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;


    /*Output Image info*/
    char output_fname[20];  //to store file name using array(allocate memory)
     FILE *fptr_output;

}DecodeInfo;
//function declarations

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo); 

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/*Extract one byte from image LSBs*/
Status decode_byte_from_lsb(char *data,char *image_buffer);

/*Decode string of given size from stego image*/
Status decode_string_from_image(char *data, int size,FILE *fptr_stego_image);

/*Decode integer value from image LSBs*/
Status decode_integer_from_lsb(int *data,FILE *fptr_stego_image);

#endif
