// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141539210();   // 0x0000000141539210
extern String_1400357E0 g_0000000141C30460;   // 0x0000000141C30460

// 0x000000014004B8A0
void sub_000000014004B8A0()
{
    sub_000000014005CDB0(&g_0000000141C30460, "Trade", 5);
    atexit(sub_0000000141539210);
}
