#!/usr/bin/env bash
# Negative test: decrypt with the wrong key should not recover the original plaintext.
set -euo pipefail

make clean
make

plaintext="0001001000110100010101100111100010011010101111001101111011110001"
key="0001001100110100010101110111100110011011101111001101111111110001"
wrong_key="0001001100110100010101110111100110011011101111001101111111110010"

ciphertext=$(printf "1 %s %s\n" "$plaintext" "$key" | ./des)
decrypted=$(printf "2 %s %s\n" "$ciphertext" "$wrong_key" | ./des)

if [[ "$decrypted" == "$plaintext" ]]; then
  echo "Wrong key negative test failed: decrypting with wrong key returned original plaintext"
  exit 1
fi

echo "Wrong key negative test passed"
