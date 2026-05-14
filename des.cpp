#include <iostream>
#include <string>
#include <vector>
using namespace std;

string normalizeInput(const string& raw) {
    string normalized;
    normalized.reserve(raw.size());
    for (char ch : raw) {
        if (ch == '0' || ch == '1') {
            normalized.push_back(ch);
        }
    }
    return normalized;
}

bool isBinaryString(const string& bits) {
    if (bits.empty()) return false;
    for (char c : bits) {
        if (c != '0' && c != '1') return false;
    }
    return true;
}

string padZero(const string& block, size_t block_size) {
    if (block.size() >= block_size) {
        return block.substr(0, block_size);
    }
    string padded = block;
    padded.append(block_size - padded.size(), '0');
    return padded;
}

vector<string> splitBlocks(const string& bits, size_t block_size) {
    vector<string> blocks;
    for (size_t pos = 0; pos < bits.size(); pos += block_size) {
        blocks.push_back(bits.substr(pos, block_size));
    }
    return blocks;
}

string initial_permutation(const string& input) {
    const int initial_permutation[64] = {
        58,50,42,34,26,18,10,2,
        60,52,44,36,28,20,12,4,
        62,54,46,38,30,22,14,6,
        64,56,48,40,32,24,16,8,
        57,49,41,33,25,17,9,1,
        59,51,43,35,27,19,11,3,
        61,53,45,37,29,21,13,5,
        63,55,47,39,31,23,15,7
    };
    string permuted;
    permuted.reserve(64);
    for (int i = 0; i < 64; i++) {
        permuted.push_back(input[initial_permutation[i] - 1]);
    }
    return permuted;
}

string inverse_initial_permutation(const string& input) {
    const int inverse_permutation[64] = {
        40,8,48,16,56,24,64,32,
        39,7,47,15,55,23,63,31,
        38,6,46,14,54,22,62,30,
        37,5,45,13,53,21,61,29,
        36,4,44,12,52,20,60,28,
        35,3,43,11,51,19,59,27,
        34,2,42,10,50,18,58,26,
        33,1,41,9,49,17,57,25
    };
    string permuted;
    permuted.reserve(64);
    for (int i = 0; i < 64; i++) {
        permuted.push_back(input[inverse_permutation[i] - 1]);
    }
    return permuted;
}

class KeyGenerator {
private:
    string key;
    vector<string> roundKeys;
    const int pc1[56] = {
        57,49,41,33,25,17,9,
        1,58,50,42,34,26,18,
        10,2,59,51,43,35,27,
        19,11,3,60,52,44,36,
        63,55,47,39,31,23,15,
        7,62,54,46,38,30,22,
        14,6,61,53,45,37,29,
        21,13,5,28,20,12,4
    };
    const int pc2[48] = {
        14,17,11,24,1,5,
        3,28,15,6,21,10,
        23,19,12,4,26,8,
        16,7,27,20,13,2,
        41,52,31,37,47,55,
        30,40,51,45,33,48,
        44,49,39,56,34,53,
        46,42,50,36,29,32
    };

    static string shift_left_once(const string& chunk) {
        return chunk.substr(1) + chunk[0];
    }

    static string shift_left_twice(const string& chunk) {
        return shift_left_once(shift_left_once(chunk));
    }

public:
    explicit KeyGenerator(const string& input_key) : key(input_key) {}

    void generateRoundKeys() {
        roundKeys.clear();
        string permutedKey;
        permutedKey.reserve(56);
        for (int i = 0; i < 56; ++i) {
            permutedKey.push_back(key[pc1[i] - 1]);
        }
        string left = permutedKey.substr(0, 28);
        string right = permutedKey.substr(28, 28);
        for (int i = 0; i < 16; ++i) {
            if (i == 0 || i == 1 || i == 8 || i == 15) {
                left = shift_left_once(left);
                right = shift_left_once(right);
            } else {
                left = shift_left_twice(left);
                right = shift_left_twice(right);
            }
            string combined = left + right;
            string roundKey;
            roundKey.reserve(48);
            for (int j = 0; j < 48; ++j) {
                roundKey.push_back(combined[pc2[j] - 1]);
            }
            roundKeys.push_back(roundKey);
        }
    }

    vector<string> getRoundKeys() const {
        return roundKeys;
    }
};

class DES {
private:
    vector<string> round_keys;
    const int expansion_table[48] = {
        32,1,2,3,4,5,4,5,
        6,7,8,9,8,9,10,11,
        12,13,12,13,14,15,16,17,
        16,17,18,19,20,21,20,21,
        22,23,24,25,24,25,26,27,
        28,29,28,29,30,31,32,1
    };
    const int permutation_tab[32] = {
        16,7,20,21,29,12,28,17,
        1,15,23,26,5,18,31,10,
        2,8,24,14,32,27,3,9,
        19,13,30,6,22,11,4,25
    };
    const int substitution_boxes[512] = {
        14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7,
        0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8,
        4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0,
        15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13,
        15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10,
        3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5,
        0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15,
        13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9,
        10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8,
        13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1,
        13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7,
        1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12,
        7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15,
        13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9,
        10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4,
        3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14,
        2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9,
        14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6,
        4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14,
        11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3,
        12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11,
        10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8,
        9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6,
        4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13,
        4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1,
        13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6,
        1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2,
        6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12,
        13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7,
        1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2,
        7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8,
        2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11
    };

    static string xorStrings(const string& a, const string& b) {
        string result;
        result.reserve(a.size());
        for (size_t i = 0; i < a.size() && i < b.size(); ++i) {
            result.push_back(a[i] != b[i] ? '1' : '0');
        }
        return result;
    }

    static int binaryToDecimal(const string& bits) {
        return stoi(bits, nullptr, 2);
    }

    static string decimalToBinary(int value, int width) {
        string result;
        result.reserve(width);
        for (int i = width - 1; i >= 0; --i) {
            result.push_back(((value >> i) & 1) ? '1' : '0');
        }
        return result;
    }

    string feistel(const string& right, const string& roundKey) const {
        string expanded;
        expanded.reserve(48);
        for (int j = 0; j < 48; j++) {
            expanded.push_back(right[expansion_table[j] - 1]);
        }
        string xored = xorStrings(expanded, roundKey);
        string substituted;
        substituted.reserve(32);
        for (int box = 0; box < 8; box++) {
            string chunk = xored.substr(box * 6, 6);
            string outer;
            outer.push_back(chunk[0]);
            outer.push_back(chunk[5]);
            int row = binaryToDecimal(outer);
            int col = binaryToDecimal(chunk.substr(1, 4));
            int index = box * 64 + row * 16 + col;
            int value = substitution_boxes[index];
            substituted += decimalToBinary(value, 4);
        }
        string permuted;
        permuted.reserve(32);
        for (int i = 0; i < 32; i++) {
            permuted.push_back(substituted[permutation_tab[i] - 1]);
        }
        return permuted;
    }

    string processBlock(const string& block, const vector<string>& keys) const {
        string permuted = initial_permutation(block);
        string left = permuted.substr(0, 32);
        string right = permuted.substr(32, 32);
        for (const string& roundKey : keys) {
            string newRight = xorStrings(left, feistel(right, roundKey));
            left = right;
            right = newRight;
        }
        string combined = right + left;
        return inverse_initial_permutation(combined);
    }

public:
    explicit DES(const vector<string>& keys) : round_keys(keys) {}

    string encryptBlock(const string& block) const {
        return processBlock(block, round_keys);
    }

    string decryptBlock(const string& block) const {
        vector<string> reverseKeys(round_keys.rbegin(), round_keys.rend());
        return processBlock(block, reverseKeys);
    }
};

string desEncrypt(const string& plaintext, const string& key) {
    KeyGenerator keygen(key);
    keygen.generateRoundKeys();
    DES des(keygen.getRoundKeys());
    string normalized = normalizeInput(plaintext);
    if (normalized.empty()) return string();
    vector<string> blocks = splitBlocks(normalized, 64);
    if (blocks.back().size() < 64) {
        blocks.back() = padZero(blocks.back(), 64);
    }
    string result;
    result.reserve(blocks.size() * 64);
    for (const string& block : blocks) {
        result += des.encryptBlock(padZero(block, 64));
    }
    return result;
}

string desDecrypt(const string& ciphertext, const string& key) {
    KeyGenerator keygen(key);
    keygen.generateRoundKeys();
    DES des(keygen.getRoundKeys());
    string normalized = normalizeInput(ciphertext);
    if (normalized.empty()) return string();
    vector<string> blocks = splitBlocks(normalized, 64);
    string result;
    result.reserve(blocks.size() * 64);
    for (const string& block : blocks) {
        result += des.decryptBlock(padZero(block, 64));
    }
    return result;
}

string tripleDESEncrypt(const string& plaintext, const string& k1, const string& k2, const string& k3) {
    string normalized = normalizeInput(plaintext);
    if (normalized.empty()) return string();
    vector<string> blocks = splitBlocks(normalized, 64);
    if (blocks.back().size() < 64) {
        blocks.back() = padZero(blocks.back(), 64);
    }
    string result;
    result.reserve(blocks.size() * 64);
    for (const string& block : blocks) {
        string padded = padZero(block, 64);
        string step1 = desEncrypt(padded, k1);
        string step2 = desDecrypt(step1, k2);
        string step3 = desEncrypt(step2, k3);
        result += step3;
    }
    return result;
}

string tripleDESDecrypt(const string& ciphertext, const string& k1, const string& k2, const string& k3) {
    string normalized = normalizeInput(ciphertext);
    if (normalized.empty()) return string();
    vector<string> blocks = splitBlocks(normalized, 64);
    string result;
    result.reserve(blocks.size() * 64);
    for (const string& block : blocks) {
        string padded = padZero(block, 64);
        string step1 = desDecrypt(padded, k3);
        string step2 = desEncrypt(step1, k2);
        string step3 = desDecrypt(step2, k1);
        result += step3;
    }
    return result;
}

bool validateKey(const string& key) {
    string normalized = normalizeInput(key);
    return normalized.size() == 64;
}

int main() {
    int mode = 0;
    if (!(cin >> mode)) {
        return 1;
    }
    if (mode == 1 || mode == 2) {
        string data;
        string key;
        if (!(cin >> data >> key)) {
            return 1;
        }
        if (!isBinaryString(normalizeInput(data)) || !validateKey(key)) {
            return 1;
        }
        if (mode == 1) {
            cout << desEncrypt(data, key);
        } else {
            cout << desDecrypt(data, key);
        }
        return 0;
    }
    if (mode == 3 || mode == 4) {
        string data;
        string k1, k2, k3;
        if (!(cin >> data >> k1 >> k2 >> k3)) {
            return 1;
        }
        if (!isBinaryString(normalizeInput(data)) || !validateKey(k1) || !validateKey(k2) || !validateKey(k3)) {
            return 1;
        }
        if (mode == 3) {
            cout << tripleDESEncrypt(data, k1, k2, k3);
        } else {
            cout << tripleDESDecrypt(data, k1, k2, k3);
        }
        return 0;
    }
    return 1;
}
