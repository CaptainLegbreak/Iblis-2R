// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141521310();   // 0x0000000141521310
extern String_1400357E0 g_00000001418F81E8;   // 0x00000001418F81E8

// 0x000000014002F600
void sub_000000014002F600()
{
    sub_000000014005CDB0(&g_00000001418F81E8, "Trade", 5);
    atexit(sub_0000000141521310);
}
