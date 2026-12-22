// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B7520();   // 0x00000001415B7520
extern char g_0000000141A88B78[];   // 0x0000000141A88B78
extern const char g_000000014171767C[];   // 0x000000014171767C

// 0x0000000140039420
void sub_0000000140039420()
{
    sub_000000014005CDA0(g_0000000141A88B78, g_000000014171767C, 5);
    atexit(sub_00000001415B7520);
}
