// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152A940();   // 0x000000014152A940
extern String_1400357E0 g_000000014199A050;   // 0x000000014199A050

// 0x0000000140039710
void sub_0000000140039710()
{
    sub_000000014005CDB0(&g_000000014199A050, "Trade", 5);
    atexit(sub_000000014152A940);
}
