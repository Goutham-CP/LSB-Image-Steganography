#include <stdio.h>
#include "encode.h"
#include "types.h"
#include"common.h"
#include<string.h>
/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

 long position;
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(uint), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(uint), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr,EncodeInfo *encInfo)
{
    // Find the size of secret file data
    // return secret file size
    fptr=fopen(encInfo->secret_fname,"r");
    fseek(fptr,0,SEEK_END);
     position = ftell(fptr);

    return position;
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{    
       int len=strlen(argv[2]);
       if(strcmp(argv[2] +len-4,".bmp")==0){
            encInfo->src_image_fname=argv[2]; // pointer assigning to pointer
            len=strlen(argv[3]);

             int dotFlag=0;
             for(int i=0;i<strlen(argv[3]);i++){
                  if(argv[3][i]=='.'){
                    dotFlag=1;
                    break;
                  }
             }


            if(dotFlag==1){
                 encInfo->secret_fname=argv[3];
                 if(argv[4]!=NULL){
                     encInfo -> stego_image_fname = argv[4];
                     
                     if(strcmp(argv[4] +strlen(argv[4])-4,".bmp")==0){
                     return e_success;
                     }else {
                        return e_failure;
                     }

                 }else if(argv[4]==NULL){
                    
                    encInfo->stego_image_fname="stego.bmp";
                    return e_success;
                 }

            }else if(dotFlag==0){
                printf("Extension not found\n");
                return e_failure;
                
            }



       }else{
        printf("Returning in bmp error\n");
        return e_failure;

       }

    // step1 -> check argv[2] having .bmp or not
         // no -> return e_failure
         // yes -> store argv[2] into encInfo -> src_image_fname = agrv[2]

    // step2 -> check argv[3] having . or not
        // no -> return e_failure
        // yes -> store argv[3] into encInfo ->secret_fname = argv[3]

    // step3 -> check argv[4] is NULL or not+
        // yes -> store default name encInfo -> stego_image_fname = "stego.bmp"
        
        // no ->check argv[4] is having .bmp or not
                //no -> return e_failure
                //yes -> store argv[4] into encInfo -> stego_image_fname = argv[4]

    // return e_success;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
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

Status check_capacity(EncodeInfo *encInfo)
{    

    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret,encInfo);

    if(encInfo->image_capacity>16+32+32+32+encInfo->size_secret_file){
        return e_success;
    }else{
        return e_failure;
    }
    // step1 -> encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);

    // step2 -> encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret)

    // step3 -> check encInfo -> image_capacity > 16+32+32+32+(encInfo -> size_secret_file * 8)
                //yes -> return e_success
                //no -> return e_failure
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{

    rewind(fptr_src_image);
     char buffer[54];
    fread(buffer,54,1,fptr_src_image);

    fwrite(buffer,54,1,fptr_dest_image);

    return e_success;

    //step1 -> rewind file pointer

    //step2 -> read 54 bytes from src file

    //step3 -> write 54 bytes into dest file
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    long pos_src=ftell(encInfo->fptr_src_image);
    long pos_dest=ftell(encInfo->fptr_stego_image);
     char buffer[8];
    int length=strlen(magic_string);
    
    for(int i=0;i<length;i++){
         unsigned int n;
         n =fread(buffer,8,1,encInfo->fptr_src_image);
     printf("n is %u\n",n);
       if(n!=1){
        printf("Error in reading\n");
        return e_failure;
       }
           encode_byte_to_lsb(magic_string[i],buffer);
           fwrite(buffer,8,1,encInfo->fptr_stego_image);
         
    }
    
  printf("Magic string was encoded successfully\n");
  return e_success;

  // char buffer[8];
    //step1 -> read 8 bytes from src file

    //step2 -> call encode_byte_to_lsb(magic_string[0], buffer)

    //step3 -> write the buffer into dest file

    //step4 -> repeat this for size of magic_string time
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb(size,buffer);

    fwrite(buffer,32,1,encInfo->fptr_stego_image);
    
    printf("Secret file extension size was encoded successfully\n");
    return e_success;

    // char buffer[32];
    //step1 -> read 32 bytes from src file

    //step2 -> call encode_size_to_lsb(size, buffer)

    //step3 -> write the buffer into dest file
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{   
     char buffer[8];
    printf("length of extn is %ld\n",strlen(file_extn));

     for(int i=0;i<strlen(file_extn);i++){
    
     fread(buffer,8,1,encInfo->fptr_src_image);
     encode_byte_to_lsb(file_extn[i],buffer);
    fwrite(buffer,8,1,encInfo->fptr_stego_image);
     }

  printf("Secret file extension was encoded successfully\n");
  return e_success;

 //step1 ->buffer[8]
 //step2 ->read 8 bytes from src file in buffer
 //pass the buffer to encode_byte_to_lsb(buffer)
 //write the encoded 8 bytes to dest file bmp
 // repeat all of these until strlen(file_extn)times .


}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{   
    char buffer[32];
    fread(buffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb(file_size,buffer);
    fwrite(buffer,32,1,encInfo->fptr_stego_image);
    printf("Secret file data size was encoded successfully]\n");
    return e_success;

    // char buffer[32];
    //step1 -> read 32 bytes from src file

    //step2 -> call encode_size_to_lsb(size, buffer)

    //step3 -> write the buffer into dest file
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{   
    char buffer[8];
  rewind(encInfo->fptr_secret);
   printf("secret size is %ld\n",encInfo -> size_secret_file);
    fread(encInfo -> secret_data, encInfo -> size_secret_file, 1, encInfo -> fptr_secret);
    printf("secret data ->%s\n",encInfo -> secret_data);
  for(int i=0;i<encInfo -> size_secret_file;i++){
    fread(buffer,8,1,encInfo->fptr_src_image);
    encode_byte_to_lsb(encInfo -> secret_data[i],buffer);
    fwrite(buffer,8,1,encInfo->fptr_stego_image);
     
  }
  printf("Secret file data was encoded successfully\n");
  return e_success;

  //step1 ->buffer[8]
 //step2 ->read 8 bytes from src file in buffer
 //pass the buffer to encode_byte_to_lsb(buffer)
 //write the encoded 8 bytes to dest file bmp
 // repeat all of these until size_secret_file times .
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{   
    int ch;
    //ch=fgetc(fptr_src);
    while((ch=fgetc(fptr_src))!=EOF){
      fputc(ch,fptr_dest);

    }
    printf("Remaining data was copied to destination successfully\n");
    printf("Encoding completed successfully\n");
     return e_success;
}

Status encode_byte_to_lsb(char data,  char *image_buffer)
{ 
    // write logic encode one char
    unsigned int bit;
    int j=7;
    for(int i=0;i<=7;i++){
          bit=(data>>j)&1;
          if(bit==1){
          image_buffer[i] = image_buffer[i] | bit;
          }else if(bit==0){
            image_buffer[i]=image_buffer[i] & ~1;
          }
          j-=1;
    }
      
  return e_success;

  //step1 ->extract the bit from every byte 
  //step2 ->add that bit to lsb of particular byte
      // -> if bit is 0, then clear particular bit in lsb without disturbing other bits image_buffer[i] & ~1;
      // ->if bit is 1, then set particular bit in lsb without disturbing other bits image_buffer[i] | bit;

}


Status encode_size_to_lsb(int size,  char *imageBuffer)
{
    // write logic encode size
    printf("Size before encoding %d\n",size);
    int j=31;
    unsigned int bit;
    for(int i=0;i<=31;i++){
          bit=size>>j & 1;
          if(bit==1){
          imageBuffer[i] = imageBuffer[i]  | bit;
          }else if(bit==0){
            imageBuffer[i]=imageBuffer[i] & ~1;
          }
          j-=1;
    }

    
  return e_success;

  //step1 ->extract the bit from every byte 
  //step2 ->add that bit to lsb of particular byte
      // -> if bit is 0, then clear particular bit in lsb without disturbing other bits image_buffer[i] & ~1;
      // ->if bit is 1, then set particular bit in lsb without disturbing other bits image_buffer[i] | bit;


}

Status do_encoding(EncodeInfo *encInfo)
{
     Status res=open_files(encInfo);

     if(res==e_failure){
           
            return e_failure;


     }else if(res==e_success){
              res=check_capacity(encInfo);

              if(res==e_success){
                   copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image);
                   encode_magic_string(MAGIC_STRING,encInfo);
                  int len=strlen(encInfo->secret_fname);

                  int c=0;
                  for(int i=len-1;i>=0;i--){
                    if(encInfo->secret_fname[i]=='.'){
                           c+=1;
                           break;
                    }
                    c+=1;
                  }


                   strcpy(encInfo->extn_secret_file, encInfo->secret_fname+len-c);
                   encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo);
                   encode_secret_file_extn(encInfo -> extn_secret_file, encInfo);
                   rewind(encInfo ->fptr_secret);
                   fseek(encInfo ->fptr_secret,0,SEEK_END);
                   long file_size=ftell(encInfo->fptr_secret);
                  encode_secret_file_size(file_size, encInfo);
                   encode_secret_file_data(encInfo); 
                   copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image);

                   fclose(encInfo->fptr_src_image);
                   fclose(encInfo->fptr_stego_image);
                   fclose(encInfo->fptr_secret);
                   return e_success;    
              }else if(res==e_failure){
                return e_failure;
              }

     }


    // step1 -> check open_files(encInfo) returning e_success or not
        // yes -> print success msg goto next step
        // no -> return e_failure

    // step2 -> check check_capacity(encInfo) is returning success or not
            // yes -> print success msg and goto next step
            // no -> print error msg and return e_failure
    
    // step3 -> call copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image)

    // step4 -> call encode_magic_string(MAGIC_STRING, encInfo)

    // step5 -> call encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo)

    //step6 -> call encode_secret_file_extn(encInfo -> extn_secret_file, encInfo)
}
