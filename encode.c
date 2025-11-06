#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "common.h"

/* Function Definitions */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (strcmp(strstr(argv[2],".bmp"),".bmp") == 0)
    {   
        //printf("INFO : BMP file validated successfully\n");
        encInfo->src_image_fname = argv[2];
    }   
    else
    {   
        return e_failure;
    }   
    if (strcmp(strstr(argv[3],".txt"),".txt") == 0)
    {   
        //printf("INFO : Secret file validated successfully\n");
        encInfo->secret_fname = argv[3];
    }   
    else
    {   
        return e_failure;
    }   
    if (argv[4] != NULL)
    {   
        encInfo->stego_image_fname = argv[4];
    }   
    else
    {   
        encInfo->stego_image_fname = "default.bmp";
        printf("INFO : Output File not mentioned. Creating %s as default\n",encInfo->stego_image_fname);
    }   
    return e_success;

}

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    //printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    //printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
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
	printf("INFO : Opening required files\n");
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {   
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }
	printf("INFO : Opened %s\n", encInfo->src_image_fname);

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {   
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }   
    printf("INFO : Opened %s\n", encInfo->secret_fname);

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {   
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }   
    printf("INFO : Opened %s\n", encInfo->stego_image_fname);

    // No failure return e_success
    return e_success;
}


uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);
    return ftell(fptr);
}


Status check_capacity(EncodeInfo *encInfo)
{
	printf("INFO : ## Encoding Procedure Started ##\n");
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);  //get bmp file size
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);        //get secret file size

	printf("INFO : Checking for secret.txt size\n");
	if (encInfo->size_secret_file)
	{
		printf("INFO : Done. Not Empty\n");
	}
	printf("INFO : Checking for beautiful.bmp capacity to handle secret.txt\n");
    if (encInfo->image_capacity > (16+32+32+32+encInfo->size_secret_file*8))
    {   
        return e_success;
    }   
    else
    {   
        return e_failure;
    }   
}



Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
	printf("INFO : Copying Image Header\n");
    char str[54];
    fseek(fptr_src_image,0,SEEK_SET);
    fread(str,54,1,fptr_src_image);     //reading 54 bytes once from beautiful.bmp and storing in str
    fwrite(str,54,1,fptr_dest_image);   //writing 54 bytes once to stego.bmp from str
    return e_success;
}



Status encode_byte_to_lsb(char data, char *image_buffer) //image_buffer -8 bytes
{
    for (int i = 0; i < 8; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> i) & 1);
    }
}





Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo) //#*, 2, structure. for file_extn->.txt,4,structure
{
    for (int i = 0; i < size; i++)
    {
        fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);//read 8 bytes once from fptr_src_image and store in image_data
        encode_byte_to_lsb(data[i], encInfo->image_data);
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image);//write or copy 8 bytes once to fptr_stego_image from image_data
    }
}



Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
	printf("INFO : Encoding Magic String Signature\n");
    encode_data_to_image(magic_string,strlen(magic_string),encInfo);
    return e_success;
}


Status encode_size_to_lsb(int size, EncodeInfo *encInfo)
{
    char str[32];
    fread(str, 32, 1, encInfo->fptr_src_image); //read 32 bytes from src image and store in str
    for (int i = 0; i < 32; i++)
    {
        str[i] = (str[i] & 0xFE) | ((size >> i) & 1);
    }
    fwrite(str, 32, 1, encInfo->fptr_stego_image); //write 32 bytes from str to stego image
    return e_success;
}


Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    encode_size_to_lsb(size,encInfo);
    return e_success;
}


Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
	printf("INFO : Encoding secret.txt File Extension\n");
    encode_data_to_image(file_extn, strlen(file_extn),encInfo);
    return e_success;
}


Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{
	printf("INFO : Encoding secret.txt File Size\n");
    encode_size_to_lsb(file_size,encInfo);
    return e_success;
}


Status encode_secret_file_data(EncodeInfo *encInfo)
{
	printf("INFO : Encoding secret.txt File Data\n");
    char str[encInfo->size_secret_file];
    fseek(encInfo->fptr_secret, 0, SEEK_SET); //move file pointer to 0th position
    fread(str, encInfo->size_secret_file, 1, encInfo->fptr_secret);
    encode_data_to_image(str, encInfo->size_secret_file,encInfo);
    return e_success;
}



Status copy_remaining_img_data(EncodeInfo *encInfo)
{
	printf("INFO : Copying Left Over Data\n");
    int len = encInfo->image_capacity + 54 - ftell(encInfo->fptr_stego_image);
    char str[len];
    fread(str, len, 1, encInfo->fptr_src_image); //read len bytes from src image and store in str
    fwrite(str, len, 1, encInfo->fptr_stego_image); //write len bytes from str to stego image 
    return e_success;
}



Status do_encoding(EncodeInfo *encInfo)
{
	if(open_files(encInfo) == e_success)
    {
		printf("INFO : Done\n");
        if(check_capacity(encInfo) == e_success)
        {
			printf("INFO : Done. Found OK\n");
            if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
            {
				printf("INFO : Done\n");
                if(encode_magic_string(MAGIC_STRING,encInfo) == e_success)
                {
					printf("INFO : Done\n");
                    strcpy(encInfo->extn_secret_file,strstr(encInfo->secret_fname,"."));  //.txt
                    if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo) == e_success)
                    {
                        if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo) == e_success)
						{
							printf("INFO : Done\n");
							if(encode_secret_file_size(encInfo->size_secret_file,encInfo) == e_success)
							{
								printf("INFO : Done\n");
								if(encode_secret_file_data(encInfo) == e_success)
								{
									printf("INFO : Done\n");
									if(copy_remaining_img_data(encInfo) == e_success)
									{
										printf("INFO : Done\n");
									}
									else
									{
										printf("INFO : Failed copying remaining data!\n");
									}
								}
								else
								{
									printf("INFO : Failed to encode secret file data!\n");
									return e_failure;
								}
							}
							else
							{
								printf("INFO : Failed to encode secret file size!\n");
								return e_failure;
							}
						}
						else
						{
							printf("INFO : Failed to Encode secret file extension!\n");
							return e_failure;
						}
					}
                    else
                    {
						printf("INFO : Encoded extn size is failed!\n");
                        return e_failure;
					}
				}
				else
				{
					printf("INFO : Encoded magic string is failure\n");
					e_failure;
				}
			}
			else
			{
				printf("INFO : BMP Header copied unsuccessfully\n");
				return e_failure;
			}
		}
		else
		{
			printf("INFO : Check capacity is failue\n");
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
