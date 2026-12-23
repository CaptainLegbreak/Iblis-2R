// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CE640();   // 0x00000001415CE640
extern char g_0000000141E58CA8[];   // 0x0000000141E58CA8
extern const char g_000000014171CE8C[];   // 0x000000014171CE8C

// 0x000000014004FC20
void sub_000000014004FC20()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E58CA8, (const char*)g_000000014171CE8C, 5);
    atexit(sub_00000001415CE640);
}
