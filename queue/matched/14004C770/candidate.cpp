// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C9280();   // 0x00000001415C9280
extern char g_0000000141E56FE8[];   // 0x0000000141E56FE8
extern const char g_0000000141720F6C[];   // 0x0000000141720F6C

// 0x000000014004C770
void sub_000000014004C770()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E56FE8, (const char*)g_0000000141720F6C, 5);
    atexit(sub_00000001415C9280);
}
