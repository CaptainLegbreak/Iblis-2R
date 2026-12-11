// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C7020();   // 0x00000001415C7020
extern char g_0000000141D1F3F0[];   // 0x0000000141D1F3F0
extern const char g_000000014171767C[];   // 0x000000014171767C

// 0x000000014004B3E0
void sub_000000014004B3E0()
{
    sub_000000014005CDA0(g_0000000141D1F3F0, g_000000014171767C, 5);
    atexit(sub_00000001415C7020);
}
