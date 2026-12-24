// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154B190();   // 0x000000014154B190
struct String_141186170;
extern String_141186170 g_0000000141DCD540;   // 0x0000000141DCD540

// 0x00000001400589D0
void sub_00000001400589D0()
{
    sub_000000014005CDB0((String_1400357E0*)((char*)&g_0000000141DCD540), "", 0);
    atexit(sub_000000014154B190);
}
