#include <stdio.h>
#include "decode.h"
#include "types.h"
#include "common.h"
#include<string.h>
#include<stdlib.h>

/* Function Definitions */


Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //a.out -d dest.bmp [output file]
    if(strstr(argv[2],".bmp") && !strcmp(strstr(argv[2],".bmp"),".bmp"))   //checks argv[2] is having .bmp or not
        decInfo->src_image_fname = argv[2];
    else   
        return e_failure;

    if(argv[3] != NULL)     //checks user given output file name or not
    {
        char *slash = strrchr(argv[3], '/');
        char *bslash = strrchr(argv[3], '\\');
        char *last_sep = (bslash > slash) ? bslash : slash;
        char *dot = strrchr(argv[3], '.');
        if(dot != NULL && (last_sep == NULL || dot > last_sep))
        {
            *dot = '\0';            //removing extention of dest. file
        }
        decInfo->secret_fname = argv[3];
    }
    else{
        decInfo->secret_fname = "output";        //default name of dest. file
    }
    return e_success;
    
}



Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char magic_buffer[8];
    size_t i;
    size_t magic_len = strlen(magic_string);
    char r_magic_string[3];
    if(magic_len >= sizeof(r_magic_string))
        return e_failure;
    
    for(i=0; i < magic_len; i++)  //runing loop for length of magic string
    {
        if(fread(magic_buffer,1,8,decInfo->fptr_src_image) != 8)
            return e_failure;
        decode_byte_from_lsb(&(r_magic_string[i]),magic_buffer);    //decoding magic string char by char
    }
    r_magic_string[i] = '\0'; 
    if(strcmp(magic_string,r_magic_string))     // comp. magic string to verify
        {
            printf("Invalid Magic string !!\n");
            return e_failure;
        }
    else
        return e_success;
}
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    int temp=0;
    if( fread(image_buffer,1,32,decInfo->fptr_src_image) == 32)
       {
        decode_size_from_lsb(&temp,image_buffer);   //decoding size of extention
       }
    else
        return e_failure;

    if(temp <= 0 || temp >= (int)sizeof(decInfo->extn_secret_file))
        return e_failure;

    decInfo->extn_secret_size = temp;
    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char image_buffer[8];
    int i;
    char temp;
    if(decInfo->extn_secret_size <= 0 || decInfo->extn_secret_size >= (int)sizeof(decInfo->extn_secret_file))
        return e_failure;
    for(i=0;i<decInfo->extn_secret_size;i++)        //decoding extention of file
    {
        if( fread(image_buffer,1,8,decInfo->fptr_src_image) == 8)
        {
         decode_byte_from_lsb(&temp,image_buffer);      
        }
        else
            return e_failure;
        decInfo->extn_secret_file[i] = temp;
    }
    decInfo->extn_secret_file[i] = '\0';
    printf("[%s]",decInfo->extn_secret_file);
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    int temp=0;
    if( fread(image_buffer,1,32,decInfo->fptr_src_image))   
       {
        decode_size_from_lsb(&temp,image_buffer);       //decoding size of file
       }
    else
        return e_failure;
    decInfo->size_secret_file = temp;
    return e_success;
}

Status open_output_file(DecodeInfo *decInfo)
{
    //concatenating  file name with extention
    char fptr_file[strlen(decInfo->secret_fname)+strlen(decInfo->extn_secret_file)+1];  
    strcpy(fptr_file,decInfo->secret_fname);
    strcat(fptr_file,decInfo->extn_secret_file);        
    printf("[%s]\n",fptr_file);

    // creating Secret file
    decInfo->fptr_secret = fopen(fptr_file, "wb");
    // Do Error handling
    if (decInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->secret_fname);

        return e_failure;
    }
    // No failure return e_success
    return e_success;
}


Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char temp;
    if(decInfo->size_secret_file <= 0)
        return e_failure;
    for(int i=0;i<decInfo->size_secret_file;i++)    //runing loop file_size times
    {
        if( fread(image_buffer,1,8,decInfo->fptr_src_image) == 8)
        {
            decode_byte_from_lsb(&temp,image_buffer);
            if(!fwrite(&temp,1,1,decInfo->fptr_secret))
                return e_failure;
        }
        else
            return e_failure;
    }
    if(ftell(decInfo->fptr_secret) == decInfo->size_secret_file)    //checking offset of both file pointers
        return e_success;
    else
        return e_failure;

 
}

Status decode_byte_from_lsb(char *data, char *image_buffer)
{   //decoding byte of data from src file
    char temp =0;
    for(int i=0;i<8;i++)
    {
        if(image_buffer[i] & 1)
        {
            temp = temp | (1<<(7-i));
        }   
    }
   *data = temp;
    return e_success;
    
}

Status decode_size_from_lsb(int *size, char *image_buffer)
{
    //decoding 4 bytes of data from src file to ddecode int value (size)
    *size = 0;
    for(int i=0;i<32;i++)
    {
        if(image_buffer[i] & 1)
        {
            *size |= (1<<(31-i));
        }
        else
        {
            *size &= ~(1<<(31-i));
        }
    }
    printf("[%d]",*size);
    return e_success;
}



static void close_decode_files(DecodeInfo *decInfo)
{
    if (decInfo->fptr_src_image != NULL)
    {
        fclose(decInfo->fptr_src_image);
        decInfo->fptr_src_image = NULL;
    }
    if (decInfo->fptr_secret != NULL)
    {
        fclose(decInfo->fptr_secret);
        decInfo->fptr_secret = NULL;
    }
}

Status do_decoding(DecodeInfo *decInfo)
{
    decInfo->fptr_src_image = NULL;
    decInfo->fptr_secret = NULL;

    printf(">> Files accessing . . . ");
    // Src Image file
    decInfo->fptr_src_image = fopen(decInfo->src_image_fname, "rb");
    // Do Error handling
    if (decInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->src_image_fname);
        printf("[Failed]\n");
        return e_failure;
    }
    else{
        printf("[Done]\n");
    } 

    printf(">> Skipping header . . . ");
    fseek(decInfo->fptr_src_image,54,SEEK_CUR);
    if(ftell(decInfo->fptr_src_image) == 54)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    printf(">> decoding Magic String . . . ");
    if(decode_magic_string(MAGIC_STRING,decInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    printf(">> decoding Extention size . . . ");
    if(decode_secret_file_extn_size(decInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    printf(">> decoding Extention . . . ");
    if(decode_secret_file_extn(decInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    printf(">> decoding File size . . . ");
    if(decode_secret_file_size(decInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    printf(">> Files accessing . . . ");
    if(open_output_file(decInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    printf(">> decoding File Data . . . ");
    if(decode_secret_file_data(decInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    close_decode_files(decInfo);
    return e_success;
}
