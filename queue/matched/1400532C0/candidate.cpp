// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141545840();   // 0x0000000141545840
extern String_1400357E0 g_0000000141C333A0;   // 0x0000000141C333A0

// 0x00000001400532C0
void sub_00000001400532C0()
{
    sub_000000014005CDB0(&g_0000000141C333A0, "Trade", 5);
    atexit(sub_0000000141545840);
}
