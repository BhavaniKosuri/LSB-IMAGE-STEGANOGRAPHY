#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "decode.h"

int main(int argc, char *argv[])
{
    if (argc < 3)
    {   
        printf("./a.out: Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n./a.out: Decoding: ./a.out -d <.bmp file> [output file]\n");
        return 1;
    }   


    EncodeInfo encInfo;     //structure variable declaration
    DecodeInfo decInfo;     //structure variable declaration

    int res = check_operation_type(argv);
    if (res == e_encode)
    {   
        if (argc < 4)
        {
            printf("./a.out: Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
            return 1;
        }
        //printf("INFO : Selected Encoding\n");
        if (read_and_validate_encode_args(argv,&encInfo) == e_success)
        {
            //printf("INFO : Read and validate encode args are successfull\n");
            if (do_encoding(&encInfo) == e_success)
            {
                printf("INFO : ## Encoding Done successfully ##\n");
            }
            else
            {
                printf("INFO : ## Encoding is failure ##\n");
                return 2;
            }
        }
        else
        {
            printf("Read and validate args are failure\n");
            return 1;
        }
    }   


    else if (res == e_decode)
    {   
        if (argc < 3)
        {
            printf("./a.out: Decoding: ./a.out -d <.bmp file> [output file]\n");
            return 1;
        }

        //printf("INFO : Selected Decoding\n");
        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            //printf("INFO : Read and validate decode args are successfull\n");
            if (do_decoding(argv, &decInfo) == e_success)
            {
                printf("INFO : ## Decoding Done Successfully ##\n");
            }
            else
            {
                printf("INFO : ## Decoding is failure ##\n");
                return 1;
            }
        }
        else
        {
            printf("Read and validate args are failure\n");
            return 1;
        }
    }   
    /*else
    {
        printf("ERROR : Unsupported option\n");
        printf("For Encoding : ./a.out -e image.bmp secret.txt [stego.bmp]\n");
        printf("For Decoding : ./a.out -d stego.bmp [data.txt]\n");
    }*/
    return 0;   
}

OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1],"-e") == 0)
        return e_encode;
    else if (strcmp(argv[1], "-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}
    

