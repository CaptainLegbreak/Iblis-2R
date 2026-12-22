// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C2C00();   // 0x00000001415C2C00
extern char g_0000000141E551C0[];   // 0x0000000141E551C0
extern const char g_000000014178B980[];   // 0x000000014178B980

// 0x0000000140048CB0
void sub_0000000140048CB0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E551C0, (const char*)g_000000014178B980, 9);
    atexit(sub_00000001415C2C00);
}
