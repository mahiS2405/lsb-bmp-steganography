# LSB BMP Steganography

[![C Build & Test](https://github.com/mahiS2405/lsb-bmp-steganography/actions/workflows/ci.yml/badge.svg)](https://github.com/mahiS2405/lsb-bmp-steganography/actions/workflows/ci.yml)

A console-based **Least Significant Bit (LSB) Steganography** tool written in C (`C11`) for hiding and extracting `.txt`, `.c`, and `.sh` secret files inside uncompressed 24-bit `.bmp` images without visible distortion.

---

## Table of Contents

- [Project Overview](#project-overview)
- [Key Features](#key-features)
- [Demonstrations](#demonstrations)
- [Technology Stack](#technology-stack)
- [Project Architecture](#project-architecture)
- [Project Folder Structure](#project-folder-structure)
- [Installation and Setup](#installation-and-setup)
- [How to Run](#how-to-run)
- [Usage Guide](#usage-guide)
- [Working Methodology](#working-methodology)
- [Testing](#testing)
- [Future Improvements](#future-improvements)
- [Author](#author)
- [License](#license)

---

## Project Overview

**LSB BMP Steganography** embeds confidential text or source payloads inside a cover `.bmp` image by modifying only the least significant bit (LSB) of each image pixel byte after the 54-byte BMP header. Because altering the lowest bit of a color channel changes pixel intensity by at most 1 out of 255, the stego-image remains visually indistinguishable from the original while allowing exact bit-for-bit recovery of the hidden file.

---

## Key Features

- **Multi-Format Secret Embedding**: Supports encoding and decoding `.txt`, `.c`, and `.sh` secret files.
- **24-bit BMP Capacity Verification**: Reads image width and height from the BMP header (`width * height * 3`) and verifies sufficient pixel capacity before encoding.
- **Magic String Authentication**: Embeds and verifies the `#*` magic marker (`MAGIC_STRING`) to detect whether an image contains a valid stego payload.
- **Streaming File I/O**: Copies the 54-byte BMP header intact, embeds metadata and payload bytes via a 4 KB buffer, and streams all remaining pixel data unchanged.
- **Automatic Extension Reconstruction**: Encodes both extension length and extension string (e.g., `.txt`, `.c`, `.sh`) so decoding restores the original file type automatically.
- **Default Output Naming**: Generates `default.bmp` when encoding without a destination argument and `output.<ext>` when decoding without an output filename.

---

## Demonstrations

Sample cover image ([beautiful.bmp](beautiful.bmp)) and sample payload ([secret.txt](secret.txt)) are included in the repository. No screenshots or video recordings are included; below is actual terminal output from encoding and decoding:

```text
$ ./steganography -e beautiful.bmp secret.txt stego.bmp
>> Operation detected . . . [Encode]
>> Files accessing . . . [Done]
>> Checking File capacity . . . [Done]
>> Copying header . . . [Done]
>> Encoding Magic String . . . [Done]
>> Encoding Extention size . . . [Done]
>> Encoding Extention . . . [Done]
>> Encoding File size . . . [Done]
>> Encoding File Data . . . [Done]
>> Encoding remaining Data . . . [Done]
Succesfully Encoded secret msg!! [file - stego.bmp]

$ ./steganography -d stego.bmp decoded
>> Operation detected . . . [Decode]
>> Files accessing . . . [Done]
>> Skipping header . . . [Done]
>> decoding Magic String . . . [Done]
>> decoding Extention size . . . [4][Done]
>> decoding Extention . . . [.txt][Done]
>> decoding File size . . . [16][Done]
>> Files accessing . . . [decoded.txt]
[Done]
>> decoding File Data . . . [Done]
Succesfully decoded secret msg!! [file - decoded]
```

---

## Technology Stack

| Category | Technology / Tool | Purpose |
| :--- | :--- | :--- |
| Language | C (`-std=c11`) | Bitwise LSB manipulation and file I/O |
| Standard Libraries | `stdio.h`, `string.h`, `stdlib.h` | Binary file streams and string parsing |
| Image Format | 24-bit Uncompressed BMP | Cover and stego-image container |
| Compiler & Build | GCC (`gcc`) & GNU Make (`Makefile`) | Building and test automation |
| CI & Testing | GitHub Actions, C `assert.h`, POSIX `sh` | Unit, CLI roundtrip, and CI verification |

---

## Project Architecture

1. **CLI Dispatcher (`main.c`)**: Parses `-e` (encode) / `-d` (decode) flags, validates argument counts, and invokes the encoder or decoder pipeline.
2. **Encoder (`encode.h`, `encode.c`)**: Validates `.bmp` / secret inputs, checks image capacity, copies the 54-byte BMP header, embeds the magic string, extension size/string, file size, and payload bits, and copies remaining image bytes.
3. **Decoder (`decode.h`, `decode.c`)**: Skips the 54-byte BMP header, verifies the `#*` magic string, extracts extension and size metadata, reconstructs the output filename, and writes decoded payload bytes.
4. **Shared Types & Constants (`types.h`, `common.h`)**: Defines `Status`, `OperationType`, `uint`, and `MAGIC_STRING`.

```mermaid
flowchart LR
    A["Cover BMP + Secret File"] --> B["Copy 54-byte BMP Header"]
    B --> C["Encode Magic String (#*)"]
    C --> D["Encode Extension Size & Extension"]
    D --> E["Encode Secret File Size & Data"]
    E --> F["Copy Remaining BMP Pixels -> Stego BMP"]
    F --> G["Decode: Skip 54B -> Verify #* -> Extract Metadata & Data"]
```

---

## Project Folder Structure

```text
Steganography_update/
├── main.c                        # Entry point and CLI operation dispatcher (-e / -d)
├── encode.h                      # EncodeInfo struct and encoding prototypes
├── encode.c                      # BMP capacity checks and LSB encoding pipeline
├── decode.h                      # DecodeInfo struct and decoding prototypes
├── decode.c                      # Magic string verification and LSB decoding pipeline
├── common.h                      # Shared MAGIC_STRING definition ("#*")
├── types.h                       # Status, OperationType enums, and uint typedef
├── beautiful.bmp                 # Sample 24-bit cover BMP image
├── secret.txt                    # Sample secret payload
├── Makefile                      # Build, test, and clean targets
├── tests/
│   ├── test_steganography.c      # Unit tests for LSB bit packing and encode/decode roundtrip
│   └── test_cli.sh               # CLI integration tests (.txt, .c, default names, invalid BMP)
├── .github/
│   └── workflows/
│       └── ci.yml                # GitHub Actions CI workflow (build & test on Ubuntu)
├── .gitignore                    # Excludes binaries, object files, and generated BMPs
├── LICENSE                       # MIT License
└── README.md                     # Project documentation
```

---

## Installation and Setup

### Prerequisites

- **C Compiler**: `gcc` (tested with GCC 13.3.0 on Linux / WSL)
- **Build Tool**: GNU `make` (optional; can compile directly with `gcc`)

### Setup

1. Clone the repository:

   ```bash
   git clone https://github.com/mahiS2405/lsb-bmp-steganography.git
   cd lsb-bmp-steganography
   ```

2. Build the executable:

   ```bash
   make
   ```

   Or compile manually without `make`:

   ```bash
   gcc -Wall -Wextra -std=c11 main.c encode.c decode.c -o steganography
   ```

---

## How to Run

### Encode a Secret File

```bash
./steganography -e beautiful.bmp secret.txt stego.bmp
```

*(If the destination `.bmp` filename is omitted, output is saved as `default.bmp`.)*

### Decode a Secret File

```bash
./steganography -d stego.bmp decoded
```

*(Creates `decoded.<original_ext>`, e.g. `decoded.txt`. If output name is omitted, it defaults to `output.<original_ext>`.)*

---

## Usage Guide

1. Prepare an uncompressed 24-bit `.bmp` cover image large enough to hold `8 * (2 + 4 + ext_len + 4 + file_size)` bits of payload + metadata.
2. Encode a `.txt`, `.c`, or `.sh` secret file using `-e`.
3. Transfer or store the generated stego `.bmp` image.
4. Extract the exact original file using `-d`.

---

## Working Methodology

1. **Header Preservation**: The first 54 bytes of the source BMP header are copied verbatim to the destination BMP so image dimensions and color format stay intact.
2. **Bit-Level Embedding (`encode_byte_to_lsb` / `encode_size_to_lsb`)**:
   - Each 8-bit character is spread across 8 consecutive image bytes by replacing bit `0` (LSB) of each image byte with bits `7..0` of the payload byte.
   - Each 32-bit integer (`extn_secret_size`, `size_secret_file`) is spread across 32 consecutive image bytes.
3. **Payload Layout in Stego BMP**:
   `[54B BMP Header]` → `[Magic String "#*"]` → `[4B Extn Length]` → `[Extn String]` → `[4B File Size]` → `[File Data]` → `[Remaining Original Pixels]`
4. **Extraction (`decode_byte_from_lsb` / `decode_size_from_lsb`)**: Reads the LSB of every 8 (or 32) image bytes to reconstruct bytes and sizes in reverse, halting immediately if `MAGIC_STRING` does not match.

---

## Testing

Run the automated unit and CLI integration test suite using:

```bash
make test
```

What `make test` executes:
- **Unit Tests (`tests/test_steganography.c`)**: Verifies `encode_byte_to_lsb`/`decode_byte_from_lsb`, `encode_size_to_lsb`/`decode_size_from_lsb`, full `beautiful.bmp` + `secret.txt` roundtrip, and rejection of unencoded BMPs.
- **CLI Integration Tests (`tests/test_cli.sh`)**: Runs `./steganography` in a temporary directory for `.txt` and `.c` payloads, default output names (`default.bmp`, `output.c`), and error exit on invalid magic strings.

To clean build artifacts:

```bash
make clean
```

---

## Future Improvements

- Add optional passphrase-based XOR or stream-cipher encryption before LSB embedding.
- Support arbitrary secret file extensions (images, PDFs, binaries) beyond `.txt`, `.c`, and `.sh`.
- Add support for 32-bit BMPs and PNG cover images.

---

## Author

**Mahesh Sindam**

---

## License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.
