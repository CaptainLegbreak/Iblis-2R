
## 2r-8hpw (claude), 2026-12-13 00:04:43

# 0x141526A90

Adds 5 for each of the four low bits of the dword at +0x30 (only when its low byte is non-zero) to the int at +0x10
and stores the sum at +0x34.

Closest (candidate.cpp, 13 bytes off): copy the flags into a local `Sides` struct with inline `Any()`
(`(unsigned char)nMask != 0`) and `Has(n)` (`(nMask >> n) & 1`), then four `if (Has(n)) nExtra += 5;`. Every
instruction matches except the register: the original accumulates in eax (`xor eax,eax`, ends `add eax,[r8+0x10]`),
ours in edx (then `mov ecx,[r8+0x10]; add ecx,edx`).

Tried without moving it: `nExtra + nBase` order, unsigned accumulator, an inline `GetPadding()` on the struct (with
and without an early `return 0`, with a named local), a member function of the layout, explicit ternaries per bit,
direct reads without the local copy (gives a second load).
