// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B1AE0();   // 0x00000001415B1AE0
extern char g_00000001419EC8B8[];   // 0x00000001419EC8B8
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x0000000140032EA0
void sub_0000000140032EA0()
{
    sub_000000014005CDA0((String_140035890*)g_00000001419EC8B8, (const char*)g_0000000141717684, 5);
    atexit(sub_00000001415B1AE0);
}
