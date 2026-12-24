// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415359D0();   // 0x00000001415359D0
extern char g_0000000141D660B0[];   // 0x0000000141D660B0

// 0x00000001400496F0
void sub_00000001400496F0()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D660B0, "world_chat", 10);
    atexit(sub_00000001415359D0);
}
