// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D22C0();   // 0x00000001415D22C0
extern char g_0000000141E5A288[];   // 0x0000000141E5A288
extern const char g_0000000141717700[];   // 0x0000000141717700

// 0x0000000140051EA0
void sub_0000000140051EA0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E5A288, (const char*)g_0000000141717700, 4);
    atexit(sub_00000001415D22C0);
}
