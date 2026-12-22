// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C3C70();   // 0x00000001415C3C70
extern char g_0000000141D1E0A0[];   // 0x0000000141D1E0A0
extern const char g_0000000141717670[];   // 0x0000000141717670

// 0x00000001400494C0
void sub_00000001400494C0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141D1E0A0, (const char*)g_0000000141717670, 9);
    atexit(sub_00000001415C3C70);
}
