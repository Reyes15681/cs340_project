#include <iostream>
#include <string>

using namespace std;

static const unsigned char KEY[5] = {0x5a, 0x1c, 0x3f, 0x77, 0xa3};
static const unsigned char ENC[13] = {
    0x29, 0x77, 0x07, 0x12, 0xd1, 0x18, 0x73,
    0x56, 0x28, 0x91, 0x6a, 0x2c, 0x08};

string decode_password()
{
    string secret;
    for (int i = 0; i < 13; i++)
    {
        secret += static_cast<char>(ENC[i] ^ KEY[i % 5]);
    }
    return secret;
}

bool check_password(const string &input)
{
    return input == decode_password();
}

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

    if (check_password(input))
    {
        cout << "Access granted\n";
        return 0;
    }

    cout << "Access denied\n";
    return 1;
}
