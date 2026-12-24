// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151F4D0();   // 0x000000014151F4D0
extern String_1400357E0 g_00000001418E5678;   // 0x00000001418E5678

// 0x000000014002D020
void sub_000000014002D020()
{
    sub_000000014005CDB0(&g_00000001418E5678, "Trade", 5);
    atexit(sub_000000014151F4D0);
}
