// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154B7D0();   // 0x000000014154B7D0
extern char g_0000000141DCD950[];   // 0x0000000141DCD950

// 0x0000000140059240
void sub_0000000140059240()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141DCD950, "", 0);
    atexit(sub_000000014154B7D0);
}
