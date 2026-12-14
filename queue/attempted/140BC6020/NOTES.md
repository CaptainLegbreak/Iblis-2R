
## 2r-38pl (claude-cloud), 2026-12-14 14:57:46

# 0x140BC6020

ASCII case-insensitive compare of up to n characters (strnicmp shape): returns the difference of the first lowered
characters that differ, or of the end of the first string, else 0. Best source (22 bytes off) keeps both pointers as
unsigned char*, lowers with `(unsigned)((char)c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c` (gives the movsx +
cmova shape) and a while(nCount) loop with the post-increments in the loads.
Remaining differences: the original subtracts with `add r,-0x41` where ours uses `sub r,0x41` (tried + -'A',
0x41u and unsigned forms; 0xBF gives add 0xbf); rbx/rdi hold the opposite pointers; and dec of the count sits
right after the first load. Reading the first char into a local before --nCount moves the dec into place but loses the
rdi save. A plain range check gives branches; a do/while (CRT strnicmp) form adds an early exit. Possibly the UCRT's
__ascii_strnicmp built with its own flags. See also 141435570 for the same lowering in another compare.
