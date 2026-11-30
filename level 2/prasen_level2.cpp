// Level 2: hashed password check.
// The plaintext password is never stored. The input is salted,
// hashed with 64-bit FNV-1a, and compared against a stored hash value.
// To get in, a reverser has to either brute-force / guess an input that
// produces the stored hash, or patch the comparison.
//
// Answer key (not in the binary): password123
// Build: make   (produces build/prasen_level2_O0, _O2, _O3)

#include <cstdint>
#include <iostream>
#include <string>

using namespace std;

static const char *SALT = "cs340::";
static const uint64_t STORED_HASH = 0x5166fae6dc7821e7ULL;

uint64_t fnv1a(const string &data)
{
    uint64_t hash = 0xcbf29ce484222325ULL; // FNV offset basis
    for (unsigned char c : data)
    {
        hash ^= c;
        hash *= 0x100000001b3ULL; // FNV prime
    }
    return hash;
}

bool check_password(const string &input)
{
    string salted = string(SALT) + input;
    return fnv1a(salted) == STORED_HASH;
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
