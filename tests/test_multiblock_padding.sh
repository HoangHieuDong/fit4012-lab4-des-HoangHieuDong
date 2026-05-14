#!/usr/bin/env bash
# Multi-block encryption with zero padding for a plaintext longer than 64 bits.
set -euo pipefail

make clean
make

plaintext="1011001100110011001100110011001100110011001100110011001100110011001100110011"
key="0001001100110100010101110111100110011011101111001101111111110001"
# plaintext length is 76 bits; padding should extend to 128 bits after processing two blocks.
padded_plaintext="$plaintext$(printf '0%.0s' {1..52})"

ciphertext=$(printf "1 %s %s\n" "$plaintext" "$key" | ./des)
if [[ ${#ciphertext} -ne 128 ]]; then
  echo "DES multi-block output length incorrect"
  echo "Expected 128 bits, got ${#ciphertext} bits"
  exit 1
fi

decrypted=$(printf "2 %s %s\n" "$ciphertext" "$key" | ./des)
if [[ "$decrypted" != "$padded_plaintext" ]]; then
  echo "DES multi-block padding round-trip failed"
  echo "Expected: $padded_plaintext"
  echo "Got:      $decrypted"
  exit 1
fi

echo "DES multi-block padding passed"
