// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141536490();   // 0x0000000141536490
extern char g_0000000141D66600[];   // 0x0000000141D66600

// 0x0000000140049CF0
void sub_0000000140049CF0()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D66600, "OSI-TRADE", 9);
    atexit(sub_0000000141536490);
}
