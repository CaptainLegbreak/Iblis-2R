// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C7220();   // 0x00000001415C7220
extern char g_0000000141E56570[];   // 0x0000000141E56570
extern const char g_000000014178B9D0[];   // 0x000000014178B9D0

// 0x000000014004B510
void sub_000000014004B510()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E56570, (const char*)g_000000014178B9D0, 13);
    atexit(sub_00000001415C7220);
}
