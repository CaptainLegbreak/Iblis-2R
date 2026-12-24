// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154B640();   // 0x000000014154B640
extern char g_0000000141DCD828[];   // 0x0000000141DCD828

// 0x0000000140058F70
void sub_0000000140058F70()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141DCD828, "", 0);
    atexit(sub_000000014154B640);
}
