#include <cstdint>
#include <iostream>
#include <string>

using namespace std;

uint64_t djb2(const string &data)
{
    uint64_t hash = 5381;
    for (unsigned char c : data)
    {
        hash = ((hash << 5) + hash) ^ c;
    }
    return hash;
}

static const uint8_t ENC[14] = {
    0x00, 0x88, 0x89, 0x4d, 0x86, 0xe0, 0x35,
    0x7f, 0xcb, 0x82, 0x8c, 0x54, 0x98, 0xff};

static const uint64_t MSG_HASH = 0x99c0a554df2a052eULL;

int main(int argc, char *argv[])
{
    string input;

    if (argc > 1)
    {
        input = argv[1];
    }
    else
    {
        cout << "Enter password: ";
        getline(cin, input);
    }

    uint64_t key = djb2(input);
    string message;
    for (int i = 0; i < 14; i++)
    {
        uint8_t ks = static_cast<uint8_t>((key >> (8 * (i % 8))) & 0xFF) ^
                     static_cast<uint8_t>((i * 31) & 0xFF);
        message += static_cast<char>(ENC[i] ^ ks);
    }

    if (djb2(message) == MSG_HASH)
    {
        cout << message << "\n";
        return 0;
    }

    cout << "Access denied\n";
    return 1;
}
