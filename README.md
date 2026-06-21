# Buffer Overflow Series

A progressive educational repository demonstrating binary exploitation techniques on Linux x86_64 systems. This project introduces modern security mitigations one by one and details the corresponding bypass strategies.

## Project Structure

```
buffer-overflow-series/
├── nivel1-basic/          - No protections: direct return-to-win exploit
│   ├── vulnerable.c
│   └── exploit.py
├── nivel2-ret2libc/       - NX enabled: return-to-libc (system("/bin/sh"))
│   ├── vulnerable.c
│   └── exploit.py
├── nivel3-rop/            - NX enabled: explicit return-oriented programming (ROP) chain
│   ├── vulnerable.c
│   └── exploit.py
├── nivel4-aslr/           - ASLR + NX enabled: leaking addresses to bypass randomization
│   ├── vulnerable.c
│   └── exploit.py
├── nivel5-canary/         - Stack Canary + NX + ASLR + PIE: brute-forcing canary via fork server
│   ├── vulnerable.c
│   ├── exploit.py
│   └── exploit_debug.py
└── build_all.sh           - Script to compile all vulnerability levels
```

## Security Mitigations and Techniques

| Level | Stack Canary | NX (Non-Executable Stack) | ASLR | PIE | Technique |
|-------|--------------|---------------------------|------|-----|-----------|
| Level 1 | Disabled | Disabled | Disabled | Disabled | Direct ret2win |
| Level 2 | Disabled | Enabled | Disabled | Disabled | Ret2libc |
| Level 3 | Disabled | Enabled | Disabled | Disabled | ROP Chain |
| Level 4 | Disabled | Enabled | Enabled | Disabled | Format String Leak + ROP |
| Level 5 | Enabled | Enabled | Enabled | Enabled | Canary Leak + ROP + ASLR Bypass |

## General Setup

To set up the lab environment and install the required tools, execute the following commands:

```bash
# Install pwntools library for Python exploit scripts
pip3 install pwntools

# Compile all levels locally
bash build_all.sh

# Configure ASLR on your system
# Disable ASLR (required for levels 1-3)
echo 0 | sudo tee /proc/sys/kernel/randomize_va_space

# Enable ASLR (required for levels 4-5)
echo 2 | sudo tee /proc/sys/kernel/randomize_va_space
```

---

## Level Details

### Level 1 - Basic Buffer Overflow

- **Concept**: Overwriting the saved Return Address (RIP) on the stack directly to hijack program control flow.
- **Compiling**:
  ```bash
  cd nivel1-basic
  gcc -o vulnerable vulnerable.c -fno-stack-protector -no-pie -z execstack -g
  ```
- **Exploitation**: Send 72 bytes of padding followed by the address of the `secret()` function.
- **Running**:
  ```bash
  echo 0 | sudo tee /proc/sys/kernel/randomize_va_space
  python3 exploit.py
  ```

### Level 2 - Return to Libc (Ret2libc)

- **Concept**: The Non-Executable Stack (NX) mitigation prevents shellcode execution on the stack. The execution is instead redirected to existing library functions such as `system()` inside `libc`.
- **Compiling**:
  ```bash
  cd nivel2-ret2libc
  gcc -o vulnerable vulnerable.c -fno-stack-protector -no-pie -g
  ```
- **Exploitation**: Inject a ROP gadget to set the RDI register (first parameter register on x86_64) to point to the `"/bin/sh"` string, then call `system()`.
- **Running**:
  ```bash
  python3 exploit.py
  ```

### Level 3 - Return-Oriented Programming (ROP)

- **Concept**: Demonstrates building an explicit ROP chain using gadgets (instruction sequences ending with `ret`) to execute commands when the stack is non-executable.
- **Compiling**:
  ```bash
  cd nivel3-rop
  gcc -o vulnerable vulnerable.c -fno-stack-protector -no-pie -g
  ```
- **Exploitation**: Combine gadgets like `pop rdi ; ret` and `ret` (for stack alignment) from the `libc` library to control program state.
- **Running**:
  ```bash
  python3 exploit.py
  ```

### Level 4 - ASLR Bypass via Address Leak

- **Concept**: Address Space Layout Randomization (ASLR) changes library and memory addresses on each execution. We bypass this by reading a known function's address to calculate the base address of `libc`, then dynamically constructing the ROP chain.
- **Compiling**:
  ```bash
  cd nivel4-aslr
  gcc -o vulnerable vulnerable.c -fno-stack-protector -no-pie -g
  ```
- **Exploitation**: Read the runtime address of `system()` printed by the binary, compute the `libc` base offset, and execute the payload.
- **Running**:
  ```bash
  echo 2 | sudo tee /proc/sys/kernel/randomize_va_space
  python3 exploit.py
  ```

### Level 5 - Stack Canary Bypass

- **Concept**: A Stack Canary is a random value placed between the buffer and the return address. Overwriting it triggers a check failure. Since the server uses a `fork()` loop, the child processes share the same Canary value. We brute-force the Canary byte-by-byte, then launch the exploit.
- **Compiling**:
  ```bash
  cd nivel5-canary
  gcc -o vulnerable vulnerable.c -fstack-protector-strong -g
  ```
- **Exploitation**: Brute-force the 8-byte Canary (with the first byte always being `\x00`), calculate the `libc` base using the leaked `system()` address, and construct a payload maintaining the Canary intact.
- **Running**:
  ```bash
  echo 2 | sudo tee /proc/sys/kernel/randomize_va_space
  python3 exploit.py
  ```

---

## Additional Tools and Resources

- [pwn.college](https://pwn.college) - Interactive platform for binary exploitation training.
- [pwntools Documentation](https://docs.pwntools.com) - Official framework documentation.
- [ROPgadget](https://github.com/JonathanSalwan/ROPgadget) - Tool for finding gadgets in binary files.
- [checksec](https://github.com/slimm609/checksec.sh) - Utility to inspect security mitigations of a compiled binary.

---

*Author: Popescu Robert-Andrei | Polytechnic University of Bucharest*
*Educational Purposes Only*
