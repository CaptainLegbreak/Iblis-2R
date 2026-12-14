
## 2r-8hy5 (claude), 2026-12-14 06:08:16

# 0x140CA0270

Move-constructs a holder: base vtable 0x141717548, sub_1402A5050 on the object at +8, moves two pointers
(source +0xB8/+0xC0 to +0xC0/+0xC8), copies a byte, derived vtable 0x1417935F0.

The body is right, but the original saves rbx it never uses (restored right after the call) and keeps the
two pointers in rsi/rdi. Ours keeps them in rdi/rbx and is 10 bytes shorter. Tried a free function and a
member function; both give the same register choice. Same dead-save family as earlier releases.
