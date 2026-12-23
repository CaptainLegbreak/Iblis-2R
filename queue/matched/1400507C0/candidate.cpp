// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CFAA0();   // 0x00000001415CFAA0
extern char g_0000000141E593B0[];   // 0x0000000141E593B0

// 0x00000001400507C0
void sub_00000001400507C0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E593B0, "world_chat", 10);
    atexit(sub_00000001415CFAA0);
}
