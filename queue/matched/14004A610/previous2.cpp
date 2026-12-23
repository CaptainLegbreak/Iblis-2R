// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C5B00();   // 0x00000001415C5B00
extern char g_0000000141E55ED0[];   // 0x0000000141E55ED0
extern const char g_000000014178B980[];   // 0x000000014178B980

// 0x000000014004A610
void sub_000000014004A610()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E55ED0, (const char*)g_000000014178B980, 9);
    atexit(sub_00000001415C5B00);
}
