// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415300C0();   // 0x00000001415300C0
extern String_1400357E0 g_0000000141C2D9E8;   // 0x0000000141C2D9E8

// 0x00000001400460B0
void sub_00000001400460B0()
{
    sub_000000014005CDB0(&g_0000000141C2D9E8, "Trade", 5);
    atexit(sub_00000001415300C0);
}
