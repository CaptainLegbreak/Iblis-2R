// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152A900();   // 0x000000014152A900
extern String_1400357E0 g_0000000141999EB8;   // 0x0000000141999EB8

// 0x00000001400396E0
void sub_00000001400396E0()
{
    sub_000000014005CDB0(&g_0000000141999EB8, "Game Chat", 9);
    atexit(sub_000000014152A900);
}
