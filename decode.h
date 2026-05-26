#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>

#include "types.h" // Contains user defined types

/*
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

typedef struct _DecodeInfo
{
    /* Source Image info */
    /*char *src_image_fname;
    FILE *fptr_src_image;  
    uint image_capacity;   

    /* Secret File Info */
    /*char *secret_fname;       
    FILE *fptr_secret;     
    char extn_secret_file[5]; 
    char secret_data[100];    
    long size_secret_file;*/   

    /* Stego Image Info */
    char *stego_File_fname; 
    FILE *fptr_stego_image;
    FILE *fptr_Decode_Write;
    char *destinationFile;
    char *OptionalName;
    char *extn_Extracted;  

} DecodeInfo;

/* Encoding function prototype */

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *DecInfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *DecInfo);

/* Get File pointers for i/p and o/p files */
Status open_files_decode(DecodeInfo *DecInfo);

/* check capacity */
//Status check_capacity(EncodeInfo *encInfo);

/* Get image size */
//uint get_image_size_for_bmp(FILE *fptr_image);

/* Get file size */
//uint get_file_size(FILE *fptr,EncodeInfo *encInfo);

/* Copy bmp image header */
//Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

/* Store Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *DecInfo);

/*Encode extension size*/
Status decode_secret_file_extn_size(int size, DecodeInfo *DecInfo);

/* Encode secret file extenstion */
Status decode_secret_file_extn(int size, DecodeInfo *DecInfo);

/* Encode secret file size */
Status decode_secret_file_size(int file_size, DecodeInfo *DecInfo);

/* Encode secret file data*/
Status decode_secret_file_data(int size , DecodeInfo *DecInfo);

/* Encode a byte into LSB of image data array */
char decode_byte_to_lsb(char *image_buffer);

// Encode a size to lsb
int decode_size_to_lsb(int size,  char *imageBuffer);


Status Open_Files_decode__Writing(DecodeInfo *DecInfo,int size,char *buffer);

/* Copy remaining image bytes from src to stego image after encoding */
//Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif
