// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153F260();   // 0x000000014153F260
extern String_1400357E0 g_0000000141C31A80;   // 0x0000000141C31A80

// 0x000000014004F470
void sub_000000014004F470()
{
    sub_000000014005CDB0(&g_0000000141C31A80, "Lobby", 5);
    atexit(sub_000000014153F260);
}
