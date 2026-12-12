// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D2F80();   // 0x00000001415D2F80
extern char g_0000000141D220F0[];   // 0x0000000141D220F0
extern const char g_000000014171767C[];   // 0x000000014171767C

// 0x00000001400525B0
void sub_00000001400525B0()
{
    sub_000000014005CDA0(g_0000000141D220F0, g_000000014171767C, 5);
    atexit(sub_00000001415D2F80);
}
