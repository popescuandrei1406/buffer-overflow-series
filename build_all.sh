#!/bin/bash


echo "=== Building Buffer Overflow Series ==="


echo "[*] Building Level 1 — No protections..."
cd nivel1-basic
gcc -o vulnerable vulnerable.c \
    -fno-stack-protector \
    -no-pie \
    -z execstack \
    -g
cd ..


echo "[*] Building Level 2 — Ret2libc..."
cd nivel2-ret2libc
gcc -o vulnerable vulnerable.c \
    -fno-stack-protector \
    -no-pie \
    -g
cd ..


echo "[*] Building Level 3 — NX + ROP..."
cd nivel3-rop
gcc -o vulnerable vulnerable.c \
    -fno-stack-protector \
    -no-pie \
    -g

cd ..


echo "[*] Building Level 4 — ASLR bypass..."
cd nivel4-aslr
gcc -o vulnerable vulnerable.c \
    -fno-stack-protector \
    -no-pie \
    -g
echo "  [!] Enable ASLR: echo 2 | sudo tee /proc/sys/kernel/randomize_va_space"
cd ..


echo "[*] Building Level 5 — All protections..."
cd nivel5-canary
gcc -o vulnerable vulnerable.c \
    -fstack-protector-strong \
    -g



echo "  [!] Enable ASLR: echo 2 | sudo tee /proc/sys/kernel/randomize_va_space"
cd ..

echo ""
echo "=== Build complete! ==="
echo ""
echo "Protections per level:"
echo "  Level 1: No Stack Canary | No NX | No ASLR | No PIE"
echo "  Level 2: No Stack Canary | NX    | No ASLR | No PIE"
echo "  Level 3: No Stack Canary | NX    | No ASLR | No PIE  (ROP required)"
echo "  Level 4: No Stack Canary | NX    | ASLR    | No PIE  (info leak required)"
echo "  Level 5: Stack Canary    | NX    | ASLR    | PIE     (full bypass)"
echo ""
echo "Setup:"
echo "  pip3 install pwntools"
echo "  Disable ASLR for levels 1-3: echo 0 | sudo tee /proc/sys/kernel/randomize_va_space"
echo "  Enable ASLR for levels 4-5:  echo 2 | sudo tee /proc/sys/kernel/randomize_va_space"
