// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415218A0();   // 0x00000001415218A0
extern String_1400357E0 g_00000001418F85B8;   // 0x00000001418F85B8

// 0x000000014002F950
void sub_000000014002F950()
{
    sub_000000014005CDB0(&g_00000001418F85B8, "Trade", 5);
    atexit(sub_00000001415218A0);
}
