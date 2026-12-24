// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141542930();   // 0x0000000141542930
extern char g_0000000141D6A940[];   // 0x0000000141D6A940

// 0x00000001400513A0
void sub_00000001400513A0()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D6A940, "public_default", 14);
    atexit(sub_0000000141542930);
}
