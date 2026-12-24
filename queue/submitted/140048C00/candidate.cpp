// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141534460();   // 0x0000000141534460
extern String_1400357E0 g_0000000141D65E18;   // 0x0000000141D65E18
// iblis: differs the string this initialiser fills, seen as its string type (0x141533460 frees its storage through char[])

// 0x0000000140048C00
void sub_0000000140048C00()
{
    sub_000000014005CDB0(&g_0000000141D65E18, "OSI-TRADE", 9);
    atexit(sub_0000000141534460);
}
