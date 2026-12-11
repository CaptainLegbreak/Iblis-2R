// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B72A0();   // 0x00000001415B72A0
extern char g_0000000141A888C8[];   // 0x0000000141A888C8
extern const char g_0000000141717670[];   // 0x0000000141717670

// 0x0000000140039310
void sub_0000000140039310()
{
    sub_000000014005CDA0(g_0000000141A888C8, g_0000000141717670, 9);
    atexit(sub_00000001415B72A0);
}
