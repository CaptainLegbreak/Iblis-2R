// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154B1E0();   // 0x000000014154B1E0
struct String_141186170;
extern String_141186170 g_0000000141DCD568;   // 0x0000000141DCD568

// 0x0000000140058A00
void sub_0000000140058A00()
{
    sub_000000014005CDB0((String_1400357E0*)((char*)&g_0000000141DCD568), "", 0);
    atexit(sub_000000014154B1E0);
}
