
## 2r-whbo (claude), 2026-12-12 06:19:06

ASCII toupper (0x1414354D0 is the tolower twin). Original: movzx r8d,cl; sub cl,'a'; cmp cl,25; lea eax,[r8-0x20];
movzx eax,al; cmova eax,r8d (int-width result, the parameter register modified in place). Tried unsigned char/char/int
returns, ternary both ways, if/return, an unsigned int local; MSVC schedules the lea/compare differently each time.
