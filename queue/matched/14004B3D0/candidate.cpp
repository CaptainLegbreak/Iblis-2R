// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141538990();   // 0x0000000141538990
extern char g_0000000141D67268[];   // 0x0000000141D67268

// 0x000000014004B3D0
void sub_000000014004B3D0()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D67268, "OSI-TRADE", 9);
    atexit(sub_0000000141538990);
}
