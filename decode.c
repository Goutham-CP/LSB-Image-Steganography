#include<stdio.h>
#include"common.h"
#include<string.h>
#include"decode.h"
#include"encode.h"
#include"types.h"
#include<string.h>
#include<stdlib.h>




Status read_and_validate_decode_args(char *argv[],DecodeInfo *DecInfo){

       int len=strlen(argv[2]);
       if(strcmp(argv[2] +len-4,".bmp")==0){
   
               DecInfo->stego_File_fname=argv[2];
               if(argv[3]!=NULL){

                        int count=0;
                        
                        while( argv[3][count]!='\0'){

                              if(argv[3][count]=='.'){
                               break;
                              }
                              if(argv[3][count]!='.' && argv[3][count]!='\0')
                              count+=1;
                        }
                    

                        char decodeOptionalName[count+1];
                        for(int i=0;i<count;i++){
                        decodeOptionalName[i]=argv[3][i];
                        }
                      decodeOptionalName[count]='\0';
                      DecInfo->OptionalName=malloc(strlen(decodeOptionalName+1));
                      strcpy(DecInfo->OptionalName,decodeOptionalName); 


               }else if(argv[3]==NULL){

                      DecInfo->OptionalName=malloc(6);
                      strcpy(DecInfo->OptionalName,"stego");


               }



       }else {

        printf("File type invalid\n");
        return e_failure;

       }


  return e_success;
  //step 1: check whether .bmp exists in file where we gonna decode arg[2]
     //->if it fails return e_failure and validation failed
// step 2: if step 1 is true, then check arg[3] having dot '.'or not if no dot there save the name without dot to DecInfo->OptionalName
// step 3: if step 2 has dot '.' , save the characters until before dot eg: stego.bmp, save DecInfo->OptionalName="stego"

}



Status open_files_decode(DecodeInfo *DecInfo)
{
    
    // Stego Image file
    DecInfo->fptr_stego_image = fopen(DecInfo->stego_File_fname, "r");
    // Do Error handling
    if (DecInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", DecInfo->stego_File_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}




Status Open_Files_decode__Writing(DecodeInfo *DecInfo,int size,char *buffer){

      DecInfo->fptr_Decode_Write = fopen(DecInfo->destinationFile, "w");
    // Do Error handling
    if (DecInfo->destinationFile == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", DecInfo->destinationFile);

        return e_failure;
    }


    fwrite(buffer,size,1,DecInfo->fptr_Decode_Write);

    // No failure 
    // ->write the secret data to the destination file 
    //  return e_success
    return e_success;



}


Status decode_magic_string(const char *magic,DecodeInfo *DecInfo){

       fseek(DecInfo->fptr_stego_image,54,SEEK_SET);
       char imageBuffer[8];
       char DecodedMagic[3];
       
        for(int i=0;i<strlen(magic);i++){
                fread(imageBuffer,8,1,DecInfo->fptr_stego_image);
                char ch=decode_byte_to_lsb(imageBuffer);
                if(magic[i]==ch){
                    DecodedMagic[i]=ch;
                    continue;
                }else if(magic[i]!=ch){

                    return e_failure;
                }

               

        }

        DecodedMagic[2]='\0';
        printf("Magic string and decoded were %s and %s\n",magic,DecodedMagic);
        if(strcmp(magic,DecodedMagic)==0){
            printf("Both Magic strings are equal and You are about to decode further\n");
        }

return e_success;
// char buffer[8];
    //step1 -> read 8 bytes from src(output file where you encoded ) file

    //step2 -> call decode_byte_to_lsb(magic_string[i], buffer)

    //step3 -> extract lsb s from every byte and convert them into a single character and return it.

    //step4 ->store the returned character to DecodedMagic[i]

    //step5 ->compare magic[i] and DecodedMagic[i]
       //->If not matching, return e_failure and magic strings not matching
       //->If matching, continue the loop

    //step5 -> repeat this for size of magic_string time

}



Status decode_secret_file_extn_size(int size,DecodeInfo *DecInfo){

       char buffer[32];
       fread(buffer,32,1,DecInfo->fptr_stego_image);
        int res = decode_size_to_lsb(size, buffer);
        printf("Successfully Decoded  secret sile size is %d\n",res);
        decode_secret_file_extn(res, DecInfo);
  
        // char buffer[32];
    //step1 -> read 32 bytes from src(file where you encoded) file

    //step2 -> call decode_size_to_lsb(size, buffer)

    //step3 -> collect the result value in terms of integer returned by the function

    //step4 ->pass this res(size) to decode_secret_file_extn(res, DecInfo);

}




Status decode_secret_file_extn(int size, DecodeInfo *DecInfo){

     char buffer[8];
     char DecodedExtension[(size+1)];
     for(int i=0;i<size;i++){
           fread(buffer,8,1,DecInfo->fptr_stego_image);
           char ch=decode_byte_to_lsb(buffer);
           DecodedExtension[i]=ch;

     }

     DecodedExtension[size]='\0';

     printf("Successfully Decoded extension is %s\n", DecodedExtension);
     DecInfo->extn_Extracted=malloc(strlen(DecodedExtension)+1);
     strcpy(DecInfo->extn_Extracted,DecodedExtension);
      DecInfo->destinationFile=malloc((strlen(DecInfo->OptionalName)+strlen(DecInfo->extn_Extracted)+1));
      strcpy( DecInfo->destinationFile,DecInfo->OptionalName);
      strcat(DecInfo->destinationFile,DecInfo->extn_Extracted);
      printf("Optional File extension %s\n",DecInfo->destinationFile);

   // char buffer[8];
    //step1 -> read 8 bytes from src(output file where you encoded ) file

    //step2 -> call decode_byte_to_lsb( buffer)

    //step3 -> extract lsb s from every byte and convert them into a single character and return it.

    //step4 ->store the returned character to DecodedExtension[i]

    //step5 -> repeat this for size (function argument)

    //step ->6 add null character to end of string DecodedExtension

    //step6 -> (now store DecodedExtension in DecInfo->extn_Extracted ) and contatenate DecInfo->OptionalName and store in DecInfo->destinationFile


}



Status decode_secret_file_size(int size, DecodeInfo *DecInfo){

    char buffer[32];
       fread(buffer,32,1,DecInfo->fptr_stego_image);
        int res = decode_size_to_lsb(size, buffer);
        printf("Successfully Decoded  secret sile data size is %d\n",res);
    
           decode_secret_file_data(res,DecInfo);

            // char buffer[32];
    //step1 -> read 32 bytes from src(file where you encoded) file

    //step2 -> call decode_size_to_lsb(size, buffer)

    //step3 -> collect the result value in terms of integer returned by the function

    //step4 ->pass this res(size) to decode_secret_file_data(res, DecInfo);

}



Status decode_secret_file_data(int size,DecodeInfo *DecInfo){

     char buffer[8];
     char DecodedSecretData[(size+1)];
     for(int i=0;i<size;i++){
           fread(buffer,8,1,DecInfo->fptr_stego_image);
           char ch=decode_byte_to_lsb(buffer);
           DecodedSecretData[i]=ch;

     }

     DecodedSecretData[size]='\0';
     printf("The decoded Data secret is %s\n",DecodedSecretData);
     Status writeFlag = Open_Files_decode__Writing(DecInfo,size,DecodedSecretData);

     // char buffer[8];
    //step1 -> read 8 bytes from src(output file where you encoded ) file

    //step2 -> call decode_byte_to_lsb( buffer)

    //step3 -> extract lsb s from every byte and convert them into a single character and return it.

    //step4 ->store the returned character to DecodedSecretData[i]

    //step5 -> repeat this for size (function argument)

    //step6 -> add null character to end of DecodedSecretData string

    //step7 ->call Open_Files_decode__Writing(DecInfo,size,DecodedSecretData) to write the data to the file and checking file
    //not oroduced error while opening 

}


 int decode_size_to_lsb(int size,  char *imageBuffer){
      char collect[33];
       for(int i=0;i<32;i++){
               
                unsigned int bit=(imageBuffer[i]) & 1;
                collect[i]=bit+'0';
 
       }
       collect[33]='\0';
       int num=atoi(collect);

       int power=0;
       int powersum=0;
       while(num!=0){
        int rem=num%10;
        num=num/10;
        int res=1;
        for(int i=0;i<power;i++){
            res=res*2;
        }
        powersum=powersum+res*rem;
        power+=1;

       }

       int returnvalue=powersum;
       return returnvalue;
    //step1 ->decode all the lsbs from 32 bytes and store in string collect and add null character at end to make it as string
    //step2 ->example :  if string has 00011101 , we should get decinam number as 29.
      //-> convert this string to int using atoi and store in num 11101 is num
      // -> use while loop until num is not equals 0,
      //-> extract remainder and multiply reminderinto 2 power value ((1*2^0) +(0*2^1)+(1*2^2)+(1*2^3)+(1*2^4) )
      

 }

char decode_byte_to_lsb(char *imagebuffer){

    char collect[9];
       for(int i=0;i<8;i++){

                unsigned int bit=(imagebuffer[i]) & 1;
                collect[i]=bit+'0';
 
       }
       collect[8]='\0';
       int num=atoi(collect);

       int power=0;
       int powersum=0;
       while(num!=0){
        int rem=num%10;
        num=num/10;
        int res=1;
        for(int i=0;i<power;i++){
            res=res*2;
        }
        powersum=powersum+res*rem;
        power+=1;

       }

       char returnvalue=powersum;
       return returnvalue;

       //step1 ->decode all the lsbs from 8 bytes and store in string collect and add null character at end to make it as string
    //step2 ->example :  if string has 00011101 , we should get decinam number as 29.
      //-> convert this string to int using atoi and store in num 11101 is num
      // -> use while loop until num is not equals 0,
      //-> extract remainder and multiply reminderinto 2 power value ((1*2^0) +(0*2^1)+(1*2^2)+(1*2^3)+(1*2^4) )
     // store the sum in variable and return the sum this is asciil value of particular character in string 


}



Status do_decoding(DecodeInfo *DecInfo){

      Status res=open_files_decode(DecInfo);
      if(res==e_success){
        printf("File opened successfully\n");
        res=decode_magic_string(MAGIC_STRING,DecInfo);
        if(res==e_failure){
            printf("Decoding Fails in Magic string (not equal)\n");
            return e_failure;
        }else if(res==e_success){
            decode_secret_file_extn_size(sizeof(int),DecInfo);
            decode_secret_file_size(sizeof(int), DecInfo);
            free(DecInfo->extn_Extracted);
            free(DecInfo->destinationFile);
            free(DecInfo->OptionalName);
            fclose(DecInfo->fptr_stego_image);
            fclose(DecInfo->fptr_Decode_Write);

            return e_success;
        }

      }else if(res==e_failure){
        printf("File not opened successfully\n");
        return e_failure;
      }

      return e_success;
}



