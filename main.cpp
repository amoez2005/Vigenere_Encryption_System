#include <iostream>
#include <string>
#include <cctype>
using namespace std;

const char ALPH[26] = {
    'A','B','C','D','E','F','G','H','I','J','K','L','M',
    'N','O','P','Q','R','S','T','U','V','W','X','Y','Z'
};

int idxAlpha(char c) {
    for (int i = 0; i < 26; i++)
        if (ALPH[i] == c) return i;
    return 0;
}

string basicEncrypt(string text, string key) {
    string out = "";
    int j = 0; // key index only for letters
    for (char c : text) {
        if (isalpha((unsigned char)c)) {
            bool low = islower((unsigned char)c);
            char p = toupper((unsigned char)c);
            char k = toupper((unsigned char)key[j % key.size()]);
            int ci = (idxAlpha(p) + idxAlpha(k)) % 26;
            char enc = ALPH[ci];
            out += low ? (char)tolower(enc) : enc;
            j++;
        } else out += c;
    }
    return out;
}

string basicDecrypt(string text, string key) {
    string out = "";
    int j = 0;
    for (char c : text) {
        if (isalpha((unsigned char)c)) {
            bool low = islower((unsigned char)c);
            char p = toupper((unsigned char)c);
            char k = toupper((unsigned char)key[j % key.size()]);
            int pi = idxAlpha(p) - idxAlpha(k);
            if (pi < 0) pi += 26;
            char dec = ALPH[pi];
            out += low ? (char)tolower(dec) : dec;
            j++;
        } else out += c;
    }
    return out;
}

// ASCII mode (32–126)
string asciiEncrypt(string text, string key) {
    string out = "";
    int j = 0;
    int start = 32, size = 95; // 32..126 => 95 chars
    for (char c : text) {
        int v = (unsigned char)c;
        if (v >= 32 && v <= 126) {
            int p = v - start;
            int k = ((unsigned char)key[j % key.size()]) - start;
            int enc = (p + k) % size;
            out += (char)(enc + start);
            j++;
        } else out += c;
    }
    return out;
}

string asciiDecrypt(string text, string key) {
    string out = "";
    int j = 0;
    int start = 32, size = 95;
    for (char c : text) {
        int v = (unsigned char)c;
        if (v >= 32 && v <= 126) {
            int p = v - start;
            int k = ((unsigned char)key[j % key.size()]) - start;
            int dec = (p - k) % size;
            if (dec < 0) dec += size;
            out += (char)(dec + start);
            j++;
        } else out += c;
    }
    return out;
}

bool onlyLetters(string s) {
    if (s.empty()) return false;
    for (char c : s) if (!isalpha((unsigned char)c)) return false;
    return true;
}

bool asciiKeyOk(string s) {
    if (s.empty()) return false;
    for (char c : s) {
        int v = (unsigned char)c;
        if (v < 32 || v > 126) return false;
    }
    return true;
}

int main() {
    string text, key;
    int mode;

    cout << "Enter text: ";
    getline(cin, text);

    cout << "Mode (1=Basic letters, 2=ASCII 32-126): ";
    cin >> mode;
    cin.ignore();

    cout << "Enter key: ";
    getline(cin, key);

    if (mode == 1) {
        if (!onlyLetters(key)) { cout << "Key must be letters only.\n"; return 0; }
        string enc = basicEncrypt(text, key);
        string dec = basicDecrypt(enc, key);
        cout << "\nEncrypted: " << enc << "\nDecrypted: " << dec << "\n";
    }
    else if (mode == 2) {
        if (!asciiKeyOk(key)) { cout << "Key must be ASCII 32-126.\n"; return 0; }
        string enc = asciiEncrypt(text, key);
        string dec = asciiDecrypt(enc, key);
        cout << "\nEncrypted: " << enc << "\nDecrypted: " << dec << "\n";
    }
    else {
        cout << "Invalid mode.\n";
    }

    return 0;
}
