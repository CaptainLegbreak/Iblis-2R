// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BFD40();   // 0x00000001415BFD40
extern char g_0000000141D1D000[];   // 0x0000000141D1D000
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x00000001400472A0
void sub_00000001400472A0()
{
    sub_000000014005CDA0(g_0000000141D1D000, g_0000000141717684, 5);
    atexit(sub_00000001415BFD40);
}
