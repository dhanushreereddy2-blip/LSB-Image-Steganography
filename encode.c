#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

Status read_and_validate_encode_args(char *argv[],EncodeInfo *encInfo)
{
    //source image check
    if(argv[2] != NULL && strstr(argv[2],".bmp")!=NULL)  //Check if source image is a valid .bmp file
    {
      encInfo -> src_image_fname = argv[2];  //if it is .bmp means store it
    }
    else 
    {
    return e_failure; //if not .bmp return it
    }

      //secret file check
    if(argv[3] != NULL && strstr(argv[3],".txt")!=NULL)//Check if secret file is provided and is valid
    {
     encInfo -> secret_fname = argv[3]; //why = bcz pointer storing the base address
     //strcpy(encInfo ->extn_secret_file,strstr(argv[3],"."));
    }
    else
    {
    return e_failure;
    }

       //stego image (optional argument)
        if(argv[4]!=NULL) // Check if stego image is provided; if not, use default name
       {
        if(strstr(argv[4],".bmp")!=NULL)  //check it is having bmp or not
        {
          encInfo ->stego_image_fname = argv[4];
        }
         else
        {
         return e_failure;
        }
       }
         else //(if your user didn't pass the name store stego.bmp default name)
        {
          encInfo ->stego_image_fname = "stego.bmp"; // Default stego image filename
        }
         return e_success;
        
} 
    //argv[2] -> .bmp -> store argv[2] in structure encInfo->src_image_fname = argv[2];

    //argv[3] -> .txt -> encInfo->secret_fname = argv[3] -> strcpy(encInfo->extn_secret_file, strstr(argv[3], "."))

    //argv[4] -> NULL-> store "stego.bmp" in structure
        //   -> no NULL -> .bmp -> store argv[4] in structure


uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);  
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image); //next 4 bytes
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;  //size of the pixel here no need subtract 54 bcz pixel doesn't contain header
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb"); //Open the source image file in binary read mode//r bcz we r not altering the source file
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)  
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);  //storing file pointer

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");  ; // Open the secret file in binary read mode
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    } 

    // Stego Image file 
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");  // Open the stego image file in binary write mode
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL) 
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

uint get_file_size(FILE *fptr) // Function to get the size of a file
{
    fseek(fptr, 0,SEEK_END);
    uint size = ftell(fptr);// Get the current position, which is the size of the file
    rewind(fptr);// Rewind the file pointer to the beginning
    return size;  //size of the file here in this 54 bytes you should subtract
}

Status check_capacity(EncodeInfo *encInfo)  // Function to check if the image can hold the secret file
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if((encInfo->image_capacity-54) > ((strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + encInfo->size_secret_file )*8))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)//copy 54 bytes header from source to dest
{
    rewind(fptr_src_image);  // move fp to 0
    char arr[54];
    fread(arr,54,1,fptr_src_image);
    fwrite(arr,54,1,fptr_dest_image);

    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)  // Function to encode a byte of data into the least significant bit of image pixels
{
    for(int i=0;i<8;i++)  //to encode 1 byte i require 8 byte
    {
        image_buffer[i] = image_buffer[i] & (~1);  //here image buffer is the array(clear the lsb of array)
        char get = (data & 1<<i )>>i;  //get the 0th bit of the data and move the bit to lsb only(Assume im getting 7 th bit and it should place in 7th pos bcz i can't to operation with 7th and lsb)
        image_buffer[i] = image_buffer[i] | get;  //set the bit
    }
    return e_success;
}

Status encode_string_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)  //here encoding string
{
    char arr[8]; //1 by 1 charcter im doing the encoding part (why 8? or 1 byte = 8 bits)
    for(int i = 0; i < size; i++)  
    {
        fread(arr, 8, 1, fptr_src_image); 
        encode_byte_to_lsb(data[i], arr); //calling func to encode 1 byte in lsb
        fwrite(arr, 8, 1, fptr_stego_image);
    }
    return e_success;
}

Status encode_integer_to_lsb(int data,char *arr)// Function to encode an integer into the least significant bits of the image
{
   for(int i=0;i<32;i++)  //int is 4 bytes * 8 = 32 
   {
    arr[i] = arr[i] & (~1); //encoding char and integer is same but size is different
    char get = (data & 1<<i )>>i;  
    arr[i] = arr[i] | get; 
   }
     return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)  // Function to encode the magic string into the image
{
    printf("Encoding magic: %s\n",MAGIC_STRING);
    encode_string_to_image(MAGIC_STRING, strlen(MAGIC_STRING), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)// Function to encode the size of the secret file extension into the image
{
    char arr[32];
    int size = strlen(file_extn);
    fread(arr, 32, 1, encInfo->fptr_src_image); 
    encode_integer_to_lsb(size, arr); //calling func to encode 1 byte in lsb
    fwrite(arr, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)// Function to encode the secret file extension into the image
{
    encode_string_to_image(file_extn,strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
     //int size = strlen(file_size); //you are encoding a int not a string so don't use strlen
    fread(arr, 32, 1, encInfo->fptr_src_image); 
    encode_integer_to_lsb(file_size, arr); 
    fwrite(arr, 32, 1, encInfo->fptr_stego_image);
    return e_success;  
}

Status encode_secret_file_data(EncodeInfo *encInfo) // Function to encode the secret file data into the image
{
  rewind(encInfo->fptr_secret); //move fp to 0 th pos

  char data_str[encInfo->size_secret_file];//string to store
  fread(data_str,1,encInfo->size_secret_file,encInfo->fptr_secret);
  encode_string_to_image(data_str,encInfo->size_secret_file, encInfo->fptr_src_image, encInfo->fptr_stego_image);
  return e_success;
}
 
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest) // Function to copy the remaining image data (after encoding) to the stego image
{
    char ch;
    while(fread(&ch,1,1,fptr_src)==1)
    {
    fwrite(&ch,1,1,fptr_dest);
    }
    return e_success;

}

 Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_failure)   // Open the necessary files for encoding
    {
         printf("ERROR : opening files\n");
         return e_failure;
    }
    printf("INFO : files opened successfully\n");
 
    if(check_capacity(encInfo) == e_failure)  // Check if the image has enough capacity to hold the secret file
     {
        printf("ERROR : Insufficient capacity\n");
        return e_failure;
    }
     printf("INFO : Check cpacity success\n");

   if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image )== e_failure) // Copy the BMP header from source to stego image
   {
      printf("ERROR : Failed to copy BMP header\n");
      return e_failure;
    }
       printf("INFO : BMP header copied successfully\n");

    if(encode_magic_string(MAGIC_STRING,encInfo) == e_failure) // Encode the magic string into the image
    {
        printf("ERROR : Failed to encode magic string\n");
        return e_failure;
    }
     printf("INFO : Magic string encoded successfully\n");

    if(encode_secret_file_extn_size(encInfo->extn_secret_file,encInfo) == e_failure) // Encode the secret file extension size
    {
      printf("ERROR :Failed to encode secret file extension size\n");
      return e_failure;
    }
     printf("INFO : Extension size encoded successfully\n");

    if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo) == e_failure) // Encode the secret file extension
    {
      printf("ERROR : Failed to encode secret file extension\n");
      return e_failure;
    }
      printf("INFO : Extension encoded successfully\n");
  
    if(encode_secret_file_size(encInfo->size_secret_file,encInfo)== e_failure) // Encode the secret file extension
    {
        printf("ERROR :Failed to encode secret file size\n");
        return e_failure;
    }
        printf("INFO : Secret file size encoded successfully\n");

    if(encode_secret_file_data(encInfo) == e_failure) // Encode the secret file data
    {
        printf("ERROR : Failed to encode secret file data\n");
        return e_failure;
    }
         printf("INFO : Secret file data encoded successfully\n");

    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image)== e_failure)  // Copy the remaining image data after encoding
    {
        printf("ERROR : Failed to copy remaining data\n");
        return e_failure;
    }
         printf("INFO : Remaining image data encoded successfully\n");

     
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);
    return e_success;
 }
  

    // open_files() == e_failure -> error -> return e_failure

    //check_capacity() == e_failure -> error -> return e_failure

    //copy_bmp_header() == e_failure -> error -> return e_failure

//     //encode_magic_string() == e_failure -> error -> return e_failure

