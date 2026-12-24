// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153C500();   // 0x000000014153C500
extern String_1400357E0 g_0000000141C30FD0;   // 0x0000000141C30FD0

// 0x000000014004D580
void sub_000000014004D580()
{
    sub_000000014005CDB0(&g_0000000141C30FD0, "Game Chat", 9);
    atexit(sub_000000014153C500);
}
