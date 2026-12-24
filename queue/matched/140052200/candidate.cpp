// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415442A0();   // 0x00000001415442A0
extern String_1400357E0 g_0000000141C32E00;   // 0x0000000141C32E00

// 0x0000000140052200
void sub_0000000140052200()
{
    sub_000000014005CDB0(&g_0000000141C32E00, "Trade", 5);
    atexit(sub_00000001415442A0);
}
