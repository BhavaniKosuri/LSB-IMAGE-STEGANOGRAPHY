#ifndef DECODE_H
#define DECODE_H

#include "types.h" //contains user defined datatypes

#define MAX_FILE_SUFFIX 4
#define MAX_SECRET_SIZE 8

typedef struct _DecodeInfo
{
    //stego image info
    char *stego_image_fname;
    FILE *fptr_stego_image;

    //data file info
    char *secret_data_fname;
    FILE *fptr_secret_data;
    int secret_extn_size;
    char secret_extn[MAX_FILE_SUFFIX];
    int secret_file_size;
    char secret_file_data[MAX_SECRET_SIZE];

} DecodeInfo;


//Decoding function prototype


//Check operation type
OperationType check_operation_type(char *argv[]);

//Read and validate Decode args from argv
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

//Perform the decoding
Status do_decoding(char *argv[], DecodeInfo *decInfo);

//Get file pointers for input and output
Status open_stego_image_file(DecodeInfo *decInfo);

//Store Magic String
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

//Decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

//Decode secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo);

//Decode secret file size
Status decode_secret_file_data_size(DecodeInfo *decInfo);

//Decode secret file data
Status decode_secret_file_data(DecodeInfo *decInfo);


//To check output file passed or not
Status create_and_open_output_file(char *argv[], DecodeInfo *decInfo);

//Decode data from image for magic string , secret extn and secret data
char decode_data_from_image(char *buffer);

//decode size from lsb for secret file extn size and data size.
int decode_size_from_lsb(char *buffer);

#endif
