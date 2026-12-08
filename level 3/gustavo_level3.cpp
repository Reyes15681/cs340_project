#include <iostream>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <vector>
#include <optional>
#include <memory>

class KeyGenerator {
public:
    virtual ~KeyGenerator() = default;
    virtual unsigned char next() = 0;
};

class XorshiftKey : public KeyGenerator {
    uint64_t state;
    static uint64_t fnv(const std::string& s) {
        uint64_t h = 1469598103934665603ULL;
        for (char c : s) { h ^= (unsigned char)c; h *= 1099511628211ULL; }
        return h;
    }
public:
    explicit XorshiftKey(const std::string& password) : state(fnv(password)) {}

    unsigned char next() override {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return static_cast<unsigned char>(state & 0xFF);
    }
};

class SecureStore {
public:
    virtual ~SecureStore() = default;
    virtual std::optional<std::string> unlock(const std::string& password) const = 0;
};

class Vault : public SecureStore {
    std::vector<unsigned char> blob;
public:
    explicit Vault(std::vector<unsigned char> ciphertext)
            : blob(std::move(ciphertext)) {}

    std::optional<std::string> unlock(const std::string& password) const override {
        std::unique_ptr<KeyGenerator> ks = std::make_unique<XorshiftKey>(password);
        std::string out;
        out.resize(blob.size());
        for (size_t i = 0; i < blob.size(); ++i)
            out[i] = static_cast<char>(blob[i] ^ ks->next());

        if (out.rfind("OK:", 0) == 0)
            return out.substr(3);
        return std::nullopt;
    }
};

int main() {
    std::unique_ptr<SecureStore> store = std::make_unique<Vault>(std::vector<unsigned char>{
            0xee, 0x83, 0x49, 0xb8, 0xc9, 0xc4, 0xb0, 0x8a, 0x82, 0xc0, 0x7e, 0x2d,
            0xfb, 0x4c, 0x33, 0x36, 0xd3, 0x65, 0xdc, 0xa4, 0x9f, 0x83, 0x3e, 0x9d,
            0x53, 0x6e, 0xdf, 0x83, 0x19, 0x15, 0x80, 0x09, 0x5d, 0x04, 0x1a, 0x4b,
            0x93, 0xe8, 0xa3, 0x56, 0x0c, 0x4a, 0xe3, 0x53, 0x04,
    });

    std::string inputString;
    std::cout << "Enter your SSN: XXX-XX-XXXX\n";
    std::getline(std::cin, inputString);

    if (auto secret = store->unlock(inputString))
    {
        std::cout << *secret << "\n";
        exit(0);
    }
    else
    {
        std::cout << "XXXXXXXXX ACCESS DENIED XXXXXXXXX\n";
        exit(1);
    }
}