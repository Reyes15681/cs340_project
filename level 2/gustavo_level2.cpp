#include <iostream>
#include <string>
#include <cstdint>

// FNV-1a: simple to read but you still have to reverse it and crack the hash
uint64_t hash(const std::string& s)
{
    uint64_t h = 1469598103934665603ULL;

    for (char c : s)
    {
        h ^= static_cast<unsigned char>(c);
        h *= 1099511628211ULL;
    }

    return h;
}


int main()
{
    const uint64_t target = 0x19A650C05CCF3CD8ULL;

    std::string inputString;
    std::cout << "Enter your SSN: XXX-XX-XXXX\n";
    std::getline(std::cin, inputString);

    if(hash(inputString) == target)
    {
        std::cout << "YOU ARE GUSTAVO MARTINEZ! LOGIN SUCCESSFUL\n";
        exit(0);
    }
    else
    {
        std::cout << "XXXXXXXXX ACCESS DENIED XXXXXXXXX\n";
        exit(1);
    }
}

