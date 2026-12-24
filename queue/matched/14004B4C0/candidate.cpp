// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141538B20();   // 0x0000000141538B20
extern char g_0000000141D67100[];   // 0x0000000141D67100

// 0x000000014004B4C0
void sub_000000014004B4C0()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D67100, "world_chat", 10);
    atexit(sub_0000000141538B20);
}
