// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141531CF0();   // 0x0000000141531CF0
extern char g_0000000141D64F68[];   // 0x0000000141D64F68

// 0x0000000140047620
void sub_0000000140047620()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D64F68, "party", 5);
    atexit(sub_0000000141531CF0);
}
