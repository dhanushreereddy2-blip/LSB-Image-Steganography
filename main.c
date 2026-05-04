/*
Description:
Name     : Dhanushree Reddy.M.Y
Code Name: LSB Image Steganography
Date     : 24/02/2026
*/


#include <stdio.h>  //builtin
#include "encode.h" //userdefined headerfile
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "decode.h"

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0) //use strcmp bcz comparing 2 strings 
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
    
}

int main(int argc, char *argv[])
{      //datatype of structure
    EncodeInfo encInfo;//var name
    DecodeInfo decInfo;

    if(argc<2)
    {
        printf("Use: ./a.out -e/-d <files>\n");
        return 0;
    }
    OperationType ret = check_operation_type(argv);

    if(ret == e_encode)
    {   
        printf("Selected encoding\n");

    if(read_and_validate_encode_args(argv,&encInfo) == e_success)  /// there are using pointer in definition so address ()
    {
         if(do_encoding(&encInfo) == e_success)
         {
            printf("Encoding Successful\n");
         }
         else
         {
            printf("Encoding failed\n");
         }
    }
     else
       {
      printf("Error: Invalid arguments\n");
       }
     }
    else if(ret == e_decode)
    {
        printf("Selected decoding\n");
        if(read_and_validate_decode_args(argv,&decInfo) == e_success)
        {
           if(do_decoding(&decInfo) == e_success)
           {
            printf("Decoding Successful\n");
           }
            else
           {
            printf("Decoding failed\n");
           }
        }
        else
        {
            printf("ERROR : Invalid decode arguments\n");
        }
    }
    else
    {
        printf("Invalid option\n");
     
    }
    //res = check_operationType(argv);

    //res -> e_encode -> read_and_validate_encodde_arg(); -> do_encoding();

    //res -> e_decode -> read_and_validate_decode_arg();  -> do_decoding();

    //res -> e_usupported -> error -> terminate
    return 0;
}
