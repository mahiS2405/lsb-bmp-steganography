/*
===============================================================================
                        Project 2: Steganography
===============================================================================

Title       : Steganography Tool (Encoding & Decoding)

Description :
    A data security module for encoding and decoding hidden data within BMP images.
    A data security application that hides confidential information within ordinary 
    digital cover files. It ensures secure communication by embedding encrypted 
    payloads into media without altering the file's visible or audible quality.

Features :
    - Multi-Format Encoding: Embeds source code (.c), scripts (.sh), and text (.txt) files.
    - LSB Insertion: Modifies only the least significant bits of the source BMP file.
    - Built-in Authentication: Uses a hardcoded magic string to verify valid stego-images.
    - Zero Visual Damage: Hides data without altering or distorting the original image quality.
    - Perfect Reconstruction: Decodes the hidden payload from the BMP file with 100% integrity.

Start Date  : 20-7-2026
End Date    : 23-7-2026

Author  : Mahesh Sindam
===============================================================================
*/
#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
OperationType check_operation_type(char *);
void arg_error()    //funtion to print helping msg for excuting operation
{
    printf("\nOptions :\n");
    printf("for Encoding -> ./steganography -e src_img.bmp secret_data.txt dest_img.bmp[Optional]\n");
    printf("for Decoding -> ./steganography -d src_img.bmp dest_img[Optional]\n");
}

int main(int argc, char *argv[])
{
    
    if(argc < 2)   // checks for min. 4 arguments are passed
        {
            printf("Enterd %d arguments, Insufficient arguments !",argc);
            arg_error();
            return 1;
        }

    if(check_operation_type(argv[1]) == e_encode)   // checks for type of operation encoding / decoding
    {
        if(argc < 4)
        {
            printf("Insufficient arguments !!");
            arg_error();
            return 1;
        }
        EncodeInfo encinfo;
        printf(">> Operation detected . . . [Encode]\n");

        if(read_and_validate_encode_args(argv,&encinfo) == e_success)
        {
            if(do_encoding(&encinfo) == e_success)
            {
                printf("Succesfully Encoded secret msg!! [file - %s]\n",encinfo.dest_image_fname);
            }
            else
            {
                printf("Encoded secret msg failed!!\n");
                return 1;
            }
        }
        else
        {
            printf("Invalid arguments . . . \n");
            arg_error();
            return 1;
        }
           
    }
    else if(check_operation_type(argv[1]) == e_decode)   // checks for type of operation encoding / decoding
    {
        if(argc < 3)
        {
            printf("Insufficient arguments !!");
            arg_error();
            return 1;
        }
        DecodeInfo decinfo;
        printf(">> Operation detected . . . [Decode]\n");
        if(read_and_validate_decode_args(argv,&decinfo) == e_success)
        {
            if(do_decoding (&decinfo) == e_success)
            {
                printf("Succesfully decoded secret msg!! [file - %s]\n",decinfo.secret_fname);
            }
            else
            {
                printf("decoded secret msg failed!!\n");
                return 1;
            }
        }
        else
        {
            printf("Invalid arguments . . . \n");
            arg_error();
            return 1;
        }
            
    }
    else
    {
        printf("Invalid Operation !!! [%s] enter -> [-e or -d]\n",argv[1]);
        arg_error();
        return 1;
    }

    return 0;
}
OperationType check_operation_type(char *symbol)
{

    if(!strcmp(symbol,"-e"))     // -e means encoding
        {
            return e_encode;
        }
    else if(!strcmp(symbol,"-d"))    //-d means decoding
        {
            return e_decode;
        } 
    else 
        {
            return e_unsupported;   // invalid option
        }   
        
    
}
