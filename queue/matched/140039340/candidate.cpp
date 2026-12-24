// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141528D60();   // 0x0000000141528D60
extern String_1400357E0 g_0000000141999860;   // 0x0000000141999860

// 0x0000000140039340
void sub_0000000140039340()
{
    sub_000000014005CDB0(&g_0000000141999860, "Game Chat", 9);
    atexit(sub_0000000141528D60);
}
