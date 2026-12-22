// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D2390();   // 0x00000001415D2390
extern char g_0000000141D21CA0[];   // 0x0000000141D21CA0
extern const char g_0000000141717670[];   // 0x0000000141717670

// 0x0000000140051EF0
void sub_0000000140051EF0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141D21CA0, (const char*)g_0000000141717670, 9);
    atexit(sub_00000001415D2390);
}
