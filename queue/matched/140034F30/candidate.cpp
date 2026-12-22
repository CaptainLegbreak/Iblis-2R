// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B44B0();   // 0x00000001415B44B0
extern char g_0000000141F96520[];   // 0x0000000141F96520
extern const char g_0000000141738170[];   // 0x0000000141738170

// 0x0000000140034F30
void sub_0000000140034F30()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141F96520, (const char*)g_0000000141738170, 42);
    atexit(sub_00000001415B44B0);
}
