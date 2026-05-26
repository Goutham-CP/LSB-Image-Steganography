/*

Name : Goutham C P
Date : 25 / 5 / 2026 
Batch Id : 26001_059


LSB Image Stegnography Project : 

This project was designed to encode the secret message to the bmp file and decode(extract ) the secret message from file and writing to another file
with extension (decoded from the bmp file where we encoded the data.) 

Here, we have two .bmp files
   ->source.bmp file
   ->output.bmp file where we copy the secret data.

   Format of command line argument : 

   ./a.out arg1 arg2 arg3 arg4

   char *argv[]={"./a.out" , "arg1", "arg2", "arg3", "arg4"};
   argc = argument count - Here totally 5 arguments . Therefore argument count=5 (totally 5 string arguments there)

   If the program is executed as ./a.out arg1 arg2 arg3 arg4, then argc will be 5, because there are 5 string arguments in total (including ./a.out). The argv array will contain:
   argv[0] = "./a.out", argv[1] = "arg1", argv[2] = "arg2", argv[3] = "arg3", argv[4] = "arg4"


   HOW IT WORKS : 

1.First we pass command line arguments : 
    (./a.out -e beautiful.bmp secret.txt optional)
    Format explanation :   (./a.out encode_mode source_bmp_file secret_data_file Optional_file )
    source_bmp_file- The file where we read the bytes and encode the following data
    secret_data_file - The file where secret data is there and need to be encoded to output.bmp file
    optional - The output file(.bmp) where we are going to write the encoded data(bytes)
     Reason for optional :
       example: if in command line(./a.out -e beautiful.bmp secret.txt output.bmp) if mentioned output.bmp, the file will be created with name "output.bmp" and 
       data will be written here.
       ->if you enter in command line arguments like this ,(./a.out -e beautiful.bmp secret.txt), by not mentioning destinastion file,
       Then file will be created automatically with the name "stego.bmp" and data will be written here .
       
    
    (./a.out -d output.bmp optional)
    Note : Here the destination where encoded data was copied (output.bmp/stego.bmp becomes source here)
    Format explanation : (./a.out decode_mode source.bmp destination_file)
    source.bmp - The file from which you are going to decode (extract the data)
    destination_file - The file where you are going to write the secret data extracted from the source.bmp 

    If -e or -d not present, then program will not proceed further and it will terminate.
 

  if -e mentioned in command line then encode operation will be performed.
   ->primary step : For encode , number of command line arguments should be 4 or 5.
      ->Apart from 4 or 5, 
      example : if you enter totally 6 arguments or 3 arguments,program will terminate.
     If you enter 4 argument or 5 arguments, it will proceed to validating the arguments

      -> Before doing encoding it will check validation stages for the entered arguments:
          1.source_bmp_file should have extension ".bmp"
          2.secret_data_file has valid extension '.'
          3.check optional(destination file)mentioned . If mentioned whether it has .bmp extension
             ->If true, destination_file_name will be assigned as name(example :  output).later file will be created with name "output"
             ->If destination file not mentioned, destination_file_name will be assigned as "stego".later file will breated with the name
             
  if -d mentioned in command line then decode operation will be performed.

Here we encode following things into the output.bmp/stego.bmp file
  ->magic string (constant length of 2)

  Note: If the magic strings don't match(decoded from file and user's), then program will terminate there itself and it will not proceed to
  decode further.
  If magic strings matches, then it will proceed to decode further.

  ->size of extension(example :  ".txt", the size is 4 (4 characters) encoding as integer)
  ->extension data (encoding all the characters present in extension string '.' , '.t' , 'x' , 't' )
  ->size of secret data(example : "Hello", the size is 5 (5 characters) encoding as integer)
  ->Secret data(encoding all the characters present in secret data string 'H' , 'e' , 'l' , 'l' , 'o' )
  
  Key concept : 
  
  1.Every byte(from user entered character) need 8 bytes from src file to encode.
  every bit of byte will be encoded in Least significant Bit of every byte read from src file.

  In other words 8 bit for integer need 32 bytes of data from src.
     -> Every bit of integer will be encoded to least significant of every byte of data.
     ->8 bit will be encoded in Least significant bit (LSB) of 8 bytes of data read from src.bmp file.

  2.Note :  Integer data type has 4 bytes of data. every byte need 8 bytes to encode, so 32 bytes need to encode the
  integer value( every bit of integer will be encoded in Least significant bit of every byte value.)
  
  In other words 32 bit for integer need 32 bytes of data from src.
     -> Every bit of integer will be encoded to least significant of every byte of data.
     ->32 bit will be encoded in Least significant bit (LSB) of 32 bytes of data read from src.bmp file.


  Here we decode following things from the output.bmp/stego.bmp file
  ->magic string (constant length of 2)
  ->size of extension(example :  ".txt", the size is 4 (4 characters) encoding as integer)
  ->extension data (encoding all the characters present in extension string '.', '.t' , 'x' , 't' )
  ->size of secret data(example : "Hello", the size is 5(5 characters) encoding as integer)
  ->Secret data(encoding all the characters present in secret data string 'H' , 'e' , 'l' , 'l' , 'o' )
  ->If decoding successful, then writing the data to the filename(which given or not given using Command Line Arguments arg[3])
        -> if arg[3] not given through command line argument, it will create the default name as "stego" and extension of file (decoded from output.bmp)
        ->example : if extension decoded was ".txt", then it will create file with filename(based on argv[3]) with extension ".txt"  
        ->in the created file, secret data will be written . 

        ->When you open the file, you will be able to see exact secret which was present in secret file.


        Note :  Here , Concept of Bitwise operators is used for encoding and decoding.

        Note : Here, maximum 100 characters can be entered in secret data file. It was designed to have maximum 100 characters
*/



#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include"decode.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    //step1 -> call check_operation_type(argv[1]);

    
    OperationType collect=check_operation_type(argv[1]);
    if(collect==e_unsupported){

        printf("Error : Unsupported\n");
        return 0;
    }

    if(collect==e_encode){
            if(argc<4 || argc>5){
                printf("Insufficient arguments for encoding\n");
                return 0;
            }else if(argc==4 || argc==5){
             EncodeInfo encInfo;
             Status result = read_and_validate_encode_args(argv,&encInfo);
             if(result==e_failure){
                printf("Error : Validation failed for encoding\n");
                return 0;
             }
             if(result==e_success){
                   printf("----------------Encoding starts -------------------\n");
                   do_encoding(&encInfo);

             }
             }
    }

    if(collect==e_decode){
        if(argc<3 || argc>4){
            printf("Insufficient arguments for decoding\n");
            return 0;
        }else if(argc==3 || argc==4){
        printf("----------------Decoding starts -------------------\n");
        DecodeInfo DecInfo;
        Status result = read_and_validate_decode_args(argv,&DecInfo);

        if(result==e_failure){

            printf("Validation fails\n");
            return 0;
        }else if(result==e_success){
            printf("Validation success\n");
            result=do_decoding(&DecInfo);
            if(result==e_failure){
                printf("decoding unsuccessful\n");
                return 0;
            }


        }
    }

    }

            // print msg
        //-e -> encode
        // declare structure variable EncodeInfo encInfo;
        // check read_and_validate_encode_args(argv, &encInfo) is e_success or not
                // no -> print error msg and return e_failure;
                // yes -> check do_encoding(&encInfo) returning e_success or not
                            // no -> print error msg and stop 
                            // yes -> print success msg and stop

}

OperationType check_operation_type(char *symbol)
{

        int l=strlen(symbol);
        if(l!=2){

            return e_unsupported;
        }

        if(strcmp(symbol,"-e")==0){
            return e_encode;
        }else if(strcmp(symbol,"-d")==0){
            return e_decode;
        }

        
        return e_unsupported;
    //step1 -> check it is -e or -d
         //-e ->return e_encode
            //-d -> return e_decode

            //return e_unsupported
}
