// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415390B0();   // 0x00000001415390B0
extern char g_0000000141D673D0[];   // 0x0000000141D673D0

// 0x000000014004B7F0
void sub_000000014004B7F0()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D673D0, "name", 4);
    atexit(sub_00000001415390B0);
}
