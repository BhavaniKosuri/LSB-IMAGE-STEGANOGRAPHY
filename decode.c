
#include <stdlib.h>
#include <stdio.h>
#include "decode.h"
#include "types.h"
#include <string.h>
#include "common.h"

//Function definitions


Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strcmp(strstr(argv[2],".bmp"),".bmp") == 0)
    {   
        //printf("INFO : BMP file validated successfully\n");
        decInfo->stego_image_fname = argv[2];
    }   
    else
    {   
        printf("./a.out: Decoding: ./a.out -d <.bmp file> < .txt file> [output file]\n");
        return e_failure;
    }   
    /*if (argv[3] != NULL)
    {
        decInfo->secret_data_fname = argv[3];
    }
    else
    {
        decInfo->secret_data_fname = "data.txt";
    }*/
    return e_success;
}


Status open_stego_image_file(DecodeInfo *decInfo)
{
    //open stego image in read mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r"); 
    //Do error handling
    if (decInfo->fptr_stego_image == NULL)
    {   
        perror("fopen");
        fprintf(stderr, "ERROR : Unable to open file %s\n", decInfo->stego_image_fname);
    
        return e_failure;
    }   

    return e_success;
}


char decode_data_from_image(char *str)
{
    char ch = 0;
    for (int i = 0; i < 8; i++)
    {   
        ch = (str[i] & 1) << i | ch; 
    }   
    return ch; //(# , * for magic string) (., t, x, t  for secret extn)
} 
 

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo)
{
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET); //move file pointer to 54th byte
    char str[8];	//to store once char from .txt of 8 bytes each
    char *ch = malloc(strlen(MAGIC_STRING));	//char array to hold the magic string

    for (int i = 0; i < strlen(MAGIC_STRING); i++)	//2 times loop will run
    {   
        fread(str, 8, 1, decInfo->fptr_stego_image);
        ch[i] = decode_data_from_image(str);
    }   

    if (strcmp(ch, MAGIC_STRING) == 0) //validate magic string is equal to ch or not(ch has base address of #*)
    {   
        return e_success;
    }   
    else
    {   
        return e_failure;
    }   
}


int decode_size_from_lsb(char *str1)
{
    int size = 0;
    for (int i = 0; i < 32; i++)
    {   
        size = (str1[i] & 1) << i | size;
    }   
    return size;
}


Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char str1[32]; //size->4(int)*8=32
    fread(str1, 32, 1, decInfo->fptr_stego_image);  //read 32 bytes from stego image
    decInfo->secret_extn_size = decode_size_from_lsb(str1);
    return e_success;
}


Status create_and_open_output_file(char *argv[], DecodeInfo *decInfo)
{
    if (argv[3] != NULL)
    {
        decInfo->secret_data_fname = argv[3];
    }
    else
    {
        decInfo->secret_data_fname = "data.txt";
        printf("INFO : Output File not mentioned. Created data.txt as default\n");
    }

    //open data file in write mode
    decInfo->fptr_secret_data = fopen(decInfo->secret_data_fname, "w");
    //Do error handling
    if (decInfo->fptr_secret_data == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR : Unable to open file %s\n", decInfo->secret_data_fname);
        return e_failure;
    }
    else
    {
        printf("INFO : Opened %s\n",decInfo->secret_data_fname);
    }
    return e_success;
}



Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char str2[8]; //for each char->8 bytes
    for (int i = 0; i < decInfo->secret_extn_size; i++) //loop run for secret extn times(here 4 times)
    {
        fread(str2, 8, 1, decInfo->fptr_stego_image);//read 8 bytes from stego image
        decInfo->secret_extn[i] = decode_data_from_image(str2);
    }

    return e_success;
}


Status decode_secret_file_data_size(DecodeInfo *decInfo)
{
    char str3[32]; //size->4(int)*8=32 bytes
    fread(str3, 32, 1, decInfo->fptr_stego_image); //read 32 bytes from stego image
    decInfo->secret_file_size = decode_size_from_lsb(str3);
    return e_success;
}


Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char str4[8]; //for each char->8 bytes
    for (int i = 0; i < decInfo->secret_file_size; i++) //loop run for secret file size times(here 25 times)
    {
        fread(str4, 8, 1, decInfo->fptr_stego_image); //read 8 bytes from stego image
        decInfo->secret_file_data[i] = decode_data_from_image(str4);

        fprintf(decInfo->fptr_secret_data, "%c",decInfo->secret_file_data[i]); //writing secret msg to data.txt
    }
    return e_success;
}


Status do_decoding(char *argv[], DecodeInfo *decInfo)
{
    printf("INFO : ## Decoding Procedure Started ##\n");
    printf("INFO : Opening required files\n");
    if (open_stego_image_file(decInfo) == e_success)
    {
        printf("INFO : Opened %s\n",decInfo->stego_image_fname);
        printf("INFO : Decoding Magic String Signature\n");
        if (decode_magic_string(MAGIC_STRING, decInfo) == e_success)
        {
            printf("INFO : Done\n");
            printf("INFO : Decoding Output File Extension\n");
            if (decode_secret_file_extn_size(decInfo) == e_success)
            {
                printf("INFO : Done\n");
                if (decode_secret_file_extn(decInfo) == e_success)
                {
                    if (create_and_open_output_file(argv, decInfo) == e_success)
                    {
                        printf("INFO : Done. Opened all required files\n");
                        printf("INFO : Decoding %s File Size\n",decInfo->secret_data_fname);
                        if (decode_secret_file_data_size(decInfo) == e_success)
                        {
                            printf("INFO : Done\n");
                            printf("INFO : Decoding %s File Data\n",decInfo->secret_data_fname);
                            if (decode_secret_file_data(decInfo) == e_success)
                            {
                                printf("INFO : Done\n");
                            }
                            else
                            {
                                printf("INFO : Decoding secret file data is failure\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("INFO : Decoding secret file data size is failure\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("INFO : Failed to open secret file\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("INFO : Decoding secret file extension is failure\n");
                    return e_failure;
                }
            }
            else
            {
                printf("INFO : Decoding secret file extension size is failure\n");
                return e_failure;
            }
        }
        else
        {
            printf("INFO : Decoding magic string is failure\n");
            return e_failure;
        }
    }
    else
    {
        printf("INFO : Open files is failure\n");
        return e_failure;
    }
    return e_success;
}
 





