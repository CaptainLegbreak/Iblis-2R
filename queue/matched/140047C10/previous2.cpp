// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C0DD0();   // 0x00000001415C0DD0
extern char g_0000000141E546A8[];   // 0x0000000141E546A8
extern const char g_000000014178B9D0[];   // 0x000000014178B9D0

// 0x0000000140047C10
void sub_0000000140047C10()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E546A8, (const char*)g_000000014178B9D0, 13);
    atexit(sub_00000001415C0DD0);
}
