# Compiler Optimization and Reverse-Engineering Difficulty

CS340 Final Project: Prasen Shakya, Lucas Wade, Gustavo Martinez

## Project Overview

Our team investigated whether compiler optimization makes it harder to reverse engineer a simple authentication program. Each of us wrote three C++ authentication programs, with each level being harder than the last. We compiled every program at `-O0`, `-O2`, and `-O3` and reverse engineered each other's binaries using Ghidra. For each binary, we tried to either recover the password or bypass the authentication check.

| Level | Idea |
|-------|------|
| 1 | Password stored as a plain string and compared directly against the input |
| 2 | Password hidden: stored as a hash (Prasen, Gustavo) or XOR-encoded (Lucas) |
| 3 | Check spread across classes with virtual methods (Prasen), or the password is used as a key to decrypt the success message (Lucas, Gustavo) |

## Artifact Inventory

```
level 1 /            # note: the folder name ends in a space
  Makefile
  prasen_level1.cpp    strcmp against a string literal
  lucas_level1.cpp     std::string == comparison
  gustavo_level1.cpp   std::string == comparison (SSN-style input)
  build/               <name>_O0, _O2, _O3

level 2/
  Makefile
  prasen_level2.cpp    salted 64-bit FNV-1a hash compared to a stored hash
  lucas_level2.cpp     password XOR-encoded with a 5-byte key, decoded at runtime
  gustavo_level2.cpp   unsalted 64-bit FNV-1a hash compared to a stored hash
  build/               <name>_O0, _O2, _O3, plus *_patched bypass binaries

level 3/
  Makefile
  prasen_level3.cpp    length, prefix, XOR, and checksum rules behind virtual methods
  lucas_level3.cpp     djb2 hash of the input is the key that decrypts the message
  gustavo_level3.cpp   FNV hash of the input seeds an xorshift keystream that decrypts the message
  build/               <name>_O0, _O2, _O3
```

Every `Makefile` is the same: it builds every `.cpp` file in its folder at `-O0`, `-O2`, and `-O3` with `-std=c++17 -Wall` and writes the output to `build/<name>_O<level>`.

The `*_patched` binaries in `level 2/build/` are copies of the level 2 binaries with the branch to the "Access denied" path replaced by NOP instructions. They were re-signed ad hoc so that macOS will run them.

## Reproduction

Requirements: Ghidra.

1. Build the binaries (or use the committed ones in each `build/` folder):
   ```sh
   cd "level 1 " && make && cd ..
   cd "level 2"  && make && cd ..
   cd "level 3"  && make && cd ..
   ```
2. **Level 1, password recovery.** The password is visible without a disassembler, at every optimization level:
   ```sh
   strings "level 1 /build/prasen_level1_O3"
   ```
   In Ghidra, the same string appears in Defined Strings.
3. **Level 2, bypass.** Run a patched binary with any input:
   ```sh
   "level 2/build/prasen_level2_O2_patched" wrong      # Access granted
   "level 2/build/prasen_level2_O2" wrong              # Access denied
   ```
   To recreate a patch: open the binary in Ghidra, find the conditional branch after the hash comparison that jumps to the "Access denied" path, replace it with a NOP, and export the program.
4. **Level 3.** Load each binary into Ghidra and try both attacks. For Lucas's and Gustavo's level 3, the success message is decrypted using a key derived from the password. Patching the final branch would therefore print the result of decrypting with the wrong key rather than the real message.

## Evidence and Findings

- **Level 1:** All three passwords (`PASSWORD123123123`, `opensesame67`, `232-33-5643`) appear in plain text in the `-O3` binaries. Optimization did not hide string literals.
- **Level 2:** Hashing or encoding the password prevented reading it directly out of the binary, but the check still ends in a single conditional branch. NOPing that branch grants access for any input at `-O0`, `-O2`, and `-O3`, and the committed patched binaries show this.
- **Level 3:** Splitting the check across virtual methods makes the control flow harder to follow, but it still ends in one pass/fail decision. The designs where the password is needed to produce the output (Lucas and Gustavo) were the only ones where patching the branch did not give the attacker anything useful.
- **Conclusion:** Compiler optimization changes how the code is laid out (inlining, register allocation, and the order of instructions), but it does not hide strings or remove the authentication logic. It should not be treated as a security measure.

## Limitations
- **Small sample:** The binaries are small, unstripped, and written by people who knew what the others were likely to do. These results may not carry over to real software.
- **Local authentication only:** All of our programs check the password locally inside the binary. Real authentication systems generally check the password on a server, where the attacker can't see or patch the code. Our results only apply to programs that authenticate locally.
- **Next steps:** Practice on crackmes written by other people, and compare Ghidra against other disassembler tools.

## Sources and Attribution

- **Ghidra** (NSA): disassembly and decompilation.
- **AI assistance:** We used Claude to learn Ghidra, and to explain assembly code in the decompiled binaries. We checked AI explanations against Ghidra's decompiler output and our own source code before relying on them.
