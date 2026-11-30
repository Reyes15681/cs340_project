// Level 3: check spread across several classes with virtual methods.
// Answer key not stored: password123
// Build: make   (produces build/prasen_level3_O0, _O2, _O3)

#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

class Rule
{
public:
    virtual ~Rule() = default;
    virtual bool check(const string &input) const = 0;
};

class LengthRule : public Rule
{
public:
    bool check(const string &input) const override
    {
        return input.size() == 11;
    }
};

class PrefixRule : public Rule
{
public:
    bool check(const string &input) const override
    {
        // Built char by char so "passwo" does not appear as a string literal.
        char expected[6];
        expected[0] = 'p';
        expected[1] = 'a';
        expected[2] = 's';
        expected[3] = 'r' + 1;
        expected[4] = 'w';
        expected[5] = 'n' + 1;
        for (int i = 0; i < 6; i++)
        {
            if (input[i] != expected[i])
            {
                return false;
            }
        }
        return true;
    }
};

class XorRule : public Rule
{
public:
    bool check(const string &input) const override
    {
        static const uint8_t encoded[5] = {0x28, 0x3e, 0x6b, 0x68, 0x69};
        for (int i = 0; i < 5; i++)
        {
            if ((static_cast<uint8_t>(input[6 + i]) ^ KEY) != encoded[i])
            {
                return false;
            }
        }
        return true;
    }

private:
    static const uint8_t KEY = 0x5A;
};

class ChecksumRule : public Rule
{
public:
    bool check(const string &input) const override
    {
        unsigned sum = 0;
        for (unsigned char c : input)
        {
            sum += c;
        }
        return (sum % 256) == 9;
    }
};

class Authenticator
{
public:
    Authenticator()
    {
        rules.push_back(make_unique<LengthRule>());
        rules.push_back(make_unique<PrefixRule>());
        rules.push_back(make_unique<XorRule>());
        rules.push_back(make_unique<ChecksumRule>());
    }

    bool authenticate(const string &input) const
    {
        for (const auto &rule : rules)
        {
            if (!rule->check(input))
            {
                return false;
            }
        }
        return true;
    }

private:
    vector<unique_ptr<Rule>> rules;
};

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

    Authenticator auth;
    if (auth.authenticate(input))
    {
        cout << "Access granted\n";
        return 0;
    }

    cout << "Access denied\n";
    return 1;
}
