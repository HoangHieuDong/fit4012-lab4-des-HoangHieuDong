#!/usr/bin/env bash
# Round-trip test: DES encrypt then decrypt returns original plaintext.
set -euo pipefail

make clean
make

plaintext="1010101111001101111011110000111100001111000011110000111100001111"
key="0001001100110100010101110111100110011011101111001101111111110001"

ciphertext=$(printf "1 %s %s\n" "$plaintext" "$key" | ./des)
decrypted=$(printf "2 %s %s\n" "$ciphertext" "$key" | ./des)

if [[ "$decrypted" != "$plaintext" ]]; then
  echo "DES round-trip failed"
  echo "Plaintext: $plaintext"
  echo "Decrypted: $decrypted"
  exit 1
fi

echo "DES round-trip passed"
