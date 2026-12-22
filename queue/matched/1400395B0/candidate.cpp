// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B8B60();   // 0x00000001415B8B60
extern char g_0000000141A88C98[];   // 0x0000000141A88C98
extern const char g_0000000141717670[];   // 0x0000000141717670

// 0x00000001400395B0
void sub_00000001400395B0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141A88C98, (const char*)g_0000000141717670, 9);
    atexit(sub_00000001415B8B60);
}
