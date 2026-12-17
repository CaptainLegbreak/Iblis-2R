
## 2r-8hpw (claude), 2026-12-17 02:29:24

0x140255AD0: replaces the inline callback at +0x80 of an object (tagged target, value at +0x88). Before that, a
non-null value goes through an obfuscated module check: a byte 0x69/0x68 (inside/outside the module range at
g_141D68230; 0xEF already encoded when that pointer is null) is encoded (rotr 3, xor 0xC7, rotl 3, xor 0xCE,
nibble table 0x141717CC8), run through 0x140078480, +4 then -4, 0x140078490, decoded with table 0x141717CE8 and
compared with g_141D68208->[0x11]; equal means a deliberate null read.
Close version: 298 vs 300. Matching now: r8 kept across the two calls (define 0x140078480/0x140078490 as static
noinline with their verified bodies), the tables as static const arrays in the unit, a volatile local for the
check byte (gives the store in each branch), and the callback as its own struct (rbx = object + 0x80).
Still different: (1) the original keeps `add cl,4; sub cl,4` between the load and the store; MSVC folds every way
I wrote it (+=/-=, signed char, one expression with casts, _addcarry_u8/_subborrow_u8). (2) The null read is
`xor eax,eax; movzx eax,byte [rax]`; ours is `mov al,[0]`.
This check looks like protection code woven into the function after compiling; if so the owner may want these
functions (the same tables and check byte) marked protected.
