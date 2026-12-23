// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D9FF0();   // 0x00000001415D9FF0
extern char g_0000000141EBCD28[];   // 0x0000000141EBCD28
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x0000000140059340
void sub_0000000140059340()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141EBCD28, (const char*)g_00000001415F6C40, 0);
    atexit(sub_00000001415D9FF0);
}
