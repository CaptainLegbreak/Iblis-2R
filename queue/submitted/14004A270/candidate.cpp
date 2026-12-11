// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C54B0();   // 0x00000001415C54B0
extern char g_0000000141D1E850[];   // 0x0000000141D1E850
extern const char g_000000014171767C[];   // 0x000000014171767C

// 0x000000014004A270
void sub_000000014004A270()
{
    sub_000000014005CDA0(g_0000000141D1E850, g_000000014171767C, 5);
    atexit(sub_00000001415C54B0);
}
