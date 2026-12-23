// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CB9D0();   // 0x00000001415CB9D0
extern char g_0000000141E57D30[];   // 0x0000000141E57D30
extern const char g_000000014171CE8C[];   // 0x000000014171CE8C

// 0x000000014004E2D0
void sub_000000014004E2D0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E57D30, (const char*)g_000000014171CE8C, 5);
    atexit(sub_00000001415CB9D0);
}
