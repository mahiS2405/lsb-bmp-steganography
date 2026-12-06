#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "common.h"

static void test_lsb_roundtrip(void)
{
    char buf[8] = {0x10, 0x21, 0x32, 0x43, 0x54, 0x65, 0x76, (char)0x87};
    char out = 0;

    assert(encode_byte_to_lsb('A', buf) == e_success);
    assert(decode_byte_from_lsb(&out, buf) == e_success);
    assert(out == 'A');

    char size_buf[32];
    memset(size_buf, 0x55, sizeof(size_buf));
    int decoded_size = 0;
    assert(encode_size_to_lsb(123456, size_buf) == e_success);
    assert(decode_size_from_lsb(&decoded_size, size_buf) == e_success);
    assert(decoded_size == 123456);
}

static void test_encode_decode_roundtrip(void)
{
    const char *stego = "/tmp/steg_unit_out.bmp";
    char out_arg[] = "/tmp/steg_unit_decoded.txt";
    char *enc_argv[] = { "steganography", "-e", "beautiful.bmp", "secret.txt", (char *)stego, NULL };
    EncodeInfo enc;
    assert(read_and_validate_encode_args(enc_argv, &enc) == e_success);
    assert(do_encoding(&enc) == e_success);

    char *dec_argv[] = { "steganography", "-d", (char *)stego, out_arg, NULL };
    DecodeInfo dec;
    assert(read_and_validate_decode_args(dec_argv, &dec) == e_success);
    assert(do_decoding(&dec) == e_success);

    FILE *orig = fopen("secret.txt", "rb");
    FILE *rest = fopen("/tmp/steg_unit_decoded.txt", "rb");
    assert(orig != NULL && rest != NULL);

    char b1[128], b2[128];
    size_t n1 = fread(b1, 1, sizeof(b1), orig);
    size_t n2 = fread(b2, 1, sizeof(b2), rest);
    assert(n1 == n2);
    assert(memcmp(b1, b2, n1) == 0);

    fclose(orig);
    fclose(rest);
    remove(stego);
    remove("/tmp/steg_unit_decoded.txt");
}

static void test_invalid_magic_rejected(void)
{
    char out_arg[] = "/tmp/steg_bad_out";
    char *dec_argv[] = { "steganography", "-d", "beautiful.bmp", out_arg, NULL };
    DecodeInfo dec;
    assert(read_and_validate_decode_args(dec_argv, &dec) == e_success);
    assert(do_decoding(&dec) == e_failure);
}

int main(void)
{
    test_lsb_roundtrip();
    test_encode_decode_roundtrip();
    test_invalid_magic_rejected();
    printf("\nAll unit tests passed!\n");
    return 0;
}
