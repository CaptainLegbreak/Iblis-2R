// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C07F0();   // 0x00000001415C07F0
extern char g_0000000141E54478[];   // 0x0000000141E54478
extern const char g_000000014178B990[];   // 0x000000014178B990

// 0x00000001400478B0
void sub_00000001400478B0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E54478, (const char*)g_000000014178B990, 11);
    atexit(sub_00000001415C07F0);
}
