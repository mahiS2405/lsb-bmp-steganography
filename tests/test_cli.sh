#!/bin/sh
set -e

REPO_DIR="$(pwd)"
BIN_PATH="$REPO_DIR/steganography"
TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

cd "$TMP_DIR"

# 1. Encode and decode secret.txt with beautiful.bmp (explicit output filenames)
"$BIN_PATH" -e "$REPO_DIR/beautiful.bmp" "$REPO_DIR/secret.txt" stego.bmp >/dev/null
"$BIN_PATH" -d stego.bmp restored >/dev/null
cmp -s "$REPO_DIR/secret.txt" restored.txt

# 2. Encode and decode a .c source file using default output filenames
printf '#include <stdio.h>\nint main(void) { return 0; }\n' > payload.c
"$BIN_PATH" -e "$REPO_DIR/beautiful.bmp" payload.c >/dev/null
test -f default.bmp
"$BIN_PATH" -d default.bmp >/dev/null
cmp -s payload.c output.c

# 3. Verify invalid BMP without magic string fails cleanly on decode
if "$BIN_PATH" -d "$REPO_DIR/beautiful.bmp" bad >/dev/null 2>&1; then
    echo "FAIL: Unencoded BMP should fail decoding"
    exit 1
fi

echo "All CLI integration tests passed!"
