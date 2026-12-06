#include<string.h>
#include <stdio.h>
#include "encode.h"
#include "common.h"
#include "types.h"

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width = 0, height = 0;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    if (fread(&width, sizeof(uint), 1, fptr_image) != 1)
        return 0;

    // Read the height (an int)
    if (fread(&height, sizeof(uint), 1, fptr_image) != 1)
        return 0;

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)  //retruns file size in bytes
{
    fseek(fptr,0,SEEK_END); // moves cursor to end of the file
    return ftell(fptr); //tells current position of cursor
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2],".bmp") && !strcmp(strstr(argv[2],".bmp"),".bmp"))   //checks argv[2] is having .bmp or not
        encInfo->src_image_fname = argv[2];
    else   
        return e_failure;

    if(strstr(argv[3],".txt") && !strcmp(strstr(argv[3],".txt"),".txt"))   //checks argv[3] is having .txt or not
      {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file,strstr(argv[3],"."));
        encInfo->size_secret_file = strlen(encInfo->extn_secret_file);
      }
    else if(strstr(argv[3],".sh") && !strcmp(strstr(argv[3],".sh"),".sh"))   //checks argv[3] is having .sh or not
      {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file,strstr(argv[3],"."));
        encInfo->size_secret_file = strlen(encInfo->extn_secret_file);
      }
    else if(strstr(argv[3],".c") && !strcmp(strstr(argv[3],".c"),".c"))   //checks argv[3] is having .c or not
      {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file,strstr(argv[3],"."));
        encInfo->size_secret_file = strlen(encInfo->extn_secret_file);
      } 
    else
    {
        printf("Invalid extention !!!\n");
        return e_failure;
    }   
        

    if(argv[4] != NULL)     //checks user given destination file name or not
    {
        if(strstr(argv[4],".bmp") && !strcmp(strstr(argv[4],".bmp"),".bmp"))
        {
            encInfo->dest_image_fname = argv[4];
        }
        else
        {
            printf("Invalid Destination file name!!!\n");
            return e_failure;
        }
    }
    else{
        encInfo->dest_image_fname = "default.bmp";      //default name of dest. file
    }
    return e_success;
}

Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = NULL;
    encInfo->fptr_secret = NULL;
    encInfo->fptr_dest_image = NULL;

    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        fclose(encInfo->fptr_src_image);
        encInfo->fptr_src_image = NULL;
        return e_failure;
    }
    //checking file size for content is present or not 
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    if(encInfo->size_secret_file <= 0)
    {
        printf("Secret file is empty !!!! ");
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);
        encInfo->fptr_src_image = NULL;
        encInfo->fptr_secret = NULL;
        return e_failure;
    }
    // Stego Image file
    encInfo->fptr_dest_image = fopen(encInfo->dest_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_dest_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->dest_image_fname);
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);
        encInfo->fptr_src_image = NULL;
        encInfo->fptr_secret = NULL;
        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    
    if(encInfo->image_capacity > 8*(2+4+strlen(encInfo->extn_secret_file)+4+encInfo->size_secret_file))  //compares capacity of files
        return e_success;
    else
        return e_failure; 
    
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)     //copies bmp header into dest file
{
    rewind(fptr_src_image);
    char img_buffer[54];
    if(fread(img_buffer,1,54,fptr_src_image))   //reads header from src bmp file 
        fwrite(img_buffer,1,54,fptr_dest_image);    // writes header into dest bmp file
    else 
        return e_failure;

    if(ftell(fptr_dest_image) == ftell(fptr_src_image)) //compares file pointer of both files
        return e_success;
    else
        return e_failure;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)   // magic sring - "#*"
{
    char magic_buffer[8];
    size_t magic_len = strlen(magic_string);
    for(size_t i=0; i < magic_len; i++)  //runs loop upto length of magic string
    {
        if( fread(magic_buffer,1,8,encInfo->fptr_src_image))
        {
         encode_byte_to_lsb(magic_string[i],magic_buffer);  //encodes magic string char by char
        }
        else
            return e_failure;
        if(!fwrite(magic_buffer,1,8,encInfo->fptr_dest_image)) //writes encoded char into dest file
            return e_failure;

    }
    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_dest_image))  //compares file pointer of both files
        return e_success;
    else
        return e_failure;
    
}
Status encode_secret_file_extn_size(EncodeInfo *encInfo)
{
    char image_buffer[32];
    if( fread(image_buffer,1,32,encInfo->fptr_src_image))   //reads 32 bytes of data to encode int value (size)
       {
        encode_size_to_lsb(strlen(encInfo->extn_secret_file),image_buffer); //encodes size in data
       }
    else
        return e_failure;

    if(!fwrite(image_buffer,1,32,encInfo->fptr_dest_image))         //writes encoded data into dest file
            return e_failure;

    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_dest_image)) //compares file pointer of both files
        return e_success;
    else
        return e_failure;
  
}

Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    char image_buffer[8];
    size_t extn_len = strlen(encInfo->extn_secret_file);
    for(size_t i=0; i < extn_len; i++)    //loop runs upto length of extn  
    {
        if( fread(image_buffer,1,8,encInfo->fptr_src_image))
        {
         encode_byte_to_lsb(encInfo->extn_secret_file[i],image_buffer); //encodes extn char by char
        }
        else
        return e_failure;
        if(!fwrite(image_buffer,1,8,encInfo->fptr_dest_image))
            return e_failure;
    }

    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_dest_image)) //compares file pointer of both files
        return e_success;
    else
        return e_failure;
   
}

Status encode_secret_file_size(EncodeInfo *encInfo)
{
    char image_buffer[32];
    if( fread(image_buffer,1,32,encInfo->fptr_src_image)) //reads 32 bytes of data to encode int value (size)
       {
        encode_size_to_lsb(encInfo->size_secret_file,image_buffer); //encodes size in data
       }
    else
        return e_failure;

    if(!fwrite(image_buffer,1,32,encInfo->fptr_dest_image))
            return e_failure;

    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_dest_image))  //compares file pointer of both files
        return e_success;
    else
        return e_failure;

}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);
    char secret_buffer[4096];
    char image_buffer[8];
    long remaining = encInfo->size_secret_file;
    while (remaining > 0)
    {
        size_t to_read = (remaining > (long)sizeof(secret_buffer)) ? sizeof(secret_buffer) : (size_t)remaining;
        size_t bytes_read = fread(secret_buffer, 1, to_read, encInfo->fptr_secret);
        if (bytes_read != to_read)
        {
            return e_failure;
        }
        for (size_t i = 0; i < bytes_read; i++)
        {
            if (fread(image_buffer, 1, 8, encInfo->fptr_src_image) == 8)
            {
                encode_byte_to_lsb(secret_buffer[i], image_buffer);
            }
            else
            {
                return e_failure;
            }
            if (fwrite(image_buffer, 1, 8, encInfo->fptr_dest_image) != 8)
            {
                return e_failure;
            }
        }
        remaining -= (long)bytes_read;
    }

    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_dest_image)) //compares file pointer of both files
        return e_success;
    else
        return e_failure;

}

Status encode_byte_to_lsb(char data, char *image_buffer)    //encodes single byte into data 
{
    for(int i=0;i<8;i++)    //loop iterates through all bytes of img buffer
    {
        if(data & (1<<(7-i)))   //checking bit of data is 1 or 0
        {
            image_buffer[i] = image_buffer[i] | 1;  //sets lsb bit of buffer[i]
        }
        else
        {
            image_buffer[i] = image_buffer[i] & ~1; //clears lsb bit of buffer[i]
        }
    }
    return e_success;
}

Status encode_size_to_lsb(int size, char *image_buffer)     //encodes int value(4 bytes) into data
{
    for(int i=0;i<32;i++)   
    {
        if(size & (1<<(31-i)))  //checks bit is 1 or 0
        {
            image_buffer[i] = image_buffer[i] | 1;  //sets lsb bit of img_buffer[i]
        }
        else
        {
            image_buffer[i] = image_buffer[i] & ~1; //clears lsb bit of img_buffer[i]
        }
    }
    return e_success;

}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    size_t byte_read;
    char image_buffer[4096];    //buffer of 4kb
    
        while((byte_read = fread(image_buffer,1,4096,fptr_src)) > 0)  //reads upto 4kb of data from src file
        {
            size_t byte_write = fwrite(image_buffer,1,byte_read,fptr_dest); //writes no of bytes readed from src file into dest file
            if(byte_read != byte_write) //checks count of bytes copied correctly or not
                return e_failure;
        };

    if(ftell(fptr_src) == ftell(fptr_dest))     //compares file pointer of both files
        return e_success;
    else
        return e_failure;

    // Copy the remaining the data from source to destination
}

static void close_encode_files(EncodeInfo *encInfo)
{
    if (encInfo->fptr_src_image != NULL)
    {
        fclose(encInfo->fptr_src_image);
        encInfo->fptr_src_image = NULL;
    }
    if (encInfo->fptr_secret != NULL)
    {
        fclose(encInfo->fptr_secret);
        encInfo->fptr_secret = NULL;
    }
    if (encInfo->fptr_dest_image != NULL)
    {
        fclose(encInfo->fptr_dest_image);
        encInfo->fptr_dest_image = NULL;
    }
}

Status do_encoding(EncodeInfo *encInfo) //calls the seroies of funtions 
{
   printf(">> Files accessing . . . ");
    if(open_files(encInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_encode_files(encInfo);
        return e_failure;
    }  

    printf(">> Checking File capacity . . . ");
    if(check_capacity(encInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_encode_files(encInfo);
        return e_failure;
    }

    printf(">> Copying header . . . ");
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_dest_image) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_encode_files(encInfo);
        return e_failure;
    }

    printf(">> Encoding Magic String . . . ");
    if(encode_magic_string(MAGIC_STRING,encInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_encode_files(encInfo);
        return e_failure;
    }

    printf(">> Encoding Extention size . . . ");
    if(encode_secret_file_extn_size(encInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_encode_files(encInfo);
        return e_failure;
    }

    printf(">> Encoding Extention . . . ");
    if(encode_secret_file_extn(encInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_encode_files(encInfo);
        return e_failure;
    }

    printf(">> Encoding File size . . . ");
    if(encode_secret_file_size(encInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_encode_files(encInfo);
        return e_failure;
    }

    printf(">> Encoding File Data . . . ");
    if(encode_secret_file_data(encInfo) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_encode_files(encInfo);
        return e_failure;
    }
    
    printf(">> Encoding remaining Data . . . ");
    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_dest_image) == e_success)
        printf("[Done]\n");
    else{
        printf("[Failed]\n");
        close_encode_files(encInfo);
        return e_failure;

    }
    close_encode_files(encInfo);
    return e_success;

}
