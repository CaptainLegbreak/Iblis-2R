// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C1C30();   // 0x00000001415C1C30
extern char g_0000000141E54B58[];   // 0x0000000141E54B58
extern const char g_000000014178B990[];   // 0x000000014178B990

// 0x0000000140048410
void sub_0000000140048410()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E54B58, (const char*)g_000000014178B990, 11);
    atexit(sub_00000001415C1C30);
}
