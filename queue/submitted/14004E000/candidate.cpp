// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CB4E0();   // 0x00000001415CB4E0
extern char g_0000000141E57B78[];   // 0x0000000141E57B78
extern const char g_000000014171CE8C[];   // 0x000000014171CE8C

// 0x000000014004E000
void sub_000000014004E000()
{
    sub_000000014005CDA0(g_0000000141E57B78, g_000000014171CE8C, 5);
    atexit(sub_00000001415CB4E0);
}
