// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B9350();   // 0x00000001415B9350
extern char g_0000000141BBB370[];   // 0x0000000141BBB370
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x000000014003A2E0
void sub_000000014003A2E0()
{
    sub_000000014005CDA0(g_0000000141BBB370, g_0000000141717684, 5);
    atexit(sub_00000001415B9350);
}
