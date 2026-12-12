// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C6330();   // 0x00000001415C6330
extern char g_0000000141D1EBB0[];   // 0x0000000141D1EBB0
extern const char g_000000014171767C[];   // 0x000000014171767C

// 0x000000014004AAB0
void sub_000000014004AAB0()
{
    sub_000000014005CDA0(g_0000000141D1EBB0, g_000000014171767C, 5);
    atexit(sub_00000001415C6330);
}
