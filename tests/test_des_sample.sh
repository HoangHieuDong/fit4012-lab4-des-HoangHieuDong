#!/usr/bin/env bash
# DES sample test using the standard DES test vector.
set -euo pipefail

make clean
make

plaintext="0001001000110100010101100111100010011010101111001101111011110001"
key="0001001100110100010101110111100110011011101111001101111111110001"
expected="1000010111101000000011010101010000001111000010101011010000000101"
output=$(printf "1 %s %s\n" "$plaintext" "$key" | ./des)

if [[ "$output" != "$expected" ]]; then
  echo "DES sample failed"
  echo "Expected: $expected"
  echo "Got:      $output"
  exit 1
fi

echo "DES sample passed"
