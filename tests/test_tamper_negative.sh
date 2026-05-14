#!/usr/bin/env bash
# Negative test: flipping one bit of ciphertext should prevent correct plaintext recovery.
set -euo pipefail

make clean
make

plaintext="0001001000110100010101100111100010011010101111001101111011110001"
key="0001001100110100010101110111100110011011101111001101111111110001"

ciphertext=$(printf "1 %s %s\n" "$plaintext" "$key" | ./des)
first_bit=${ciphertext:0:1}
flipped_bit=$((1 - first_bit))
tampered="$flipped_bit${ciphertext:1}"

decrypted=$(printf "2 %s %s\n" "$tampered" "$key" | ./des)
if [[ "$decrypted" == "$plaintext" ]]; then
  echo "Tamper negative test failed: altered ciphertext still decrypted to original plaintext"
  exit 1
fi

echo "Tamper negative test passed"
