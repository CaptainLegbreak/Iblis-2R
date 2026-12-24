// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154CD60();   // 0x000000014154CD60
extern String_1400357E0 g_0000000141DCE7C8;   // 0x0000000141DCE7C8

// 0x000000014005B8F0
void sub_000000014005B8F0()
{
    sub_000000014005CDB0(&g_0000000141DCE7C8, "OSI-TRADE", 9);
    atexit(sub_000000014154CD60);
}
