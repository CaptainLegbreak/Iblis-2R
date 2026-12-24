// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141540790();   // 0x0000000141540790
extern char g_0000000141D69D60[];   // 0x0000000141D69D60

// 0x0000000140050080
void sub_0000000140050080()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D69D60, "OSI-CUSTOM", 10);
    atexit(sub_0000000141540790);
}
