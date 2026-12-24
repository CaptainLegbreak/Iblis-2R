// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141520D00();   // 0x0000000141520D00
extern String_1400357E0 g_00000001418E6498;   // 0x00000001418E6498

// 0x000000014002F390
void sub_000000014002F390()
{
    sub_000000014005CDB0(&g_00000001418E6498, "Trade", 5);
    atexit(sub_0000000141520D00);
}
