// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CE1F0();   // 0x00000001415CE1F0
extern char g_0000000141E58B18[];   // 0x0000000141E58B18
extern const char g_000000014178B9C0[];   // 0x000000014178B9C0

// 0x000000014004F9B0
void sub_000000014004F9B0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E58B18, (const char*)g_000000014178B9C0, 10);
    atexit(sub_00000001415CE1F0);
}
