// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D0BB0();   // 0x00000001415D0BB0
extern char g_0000000141D21790[];   // 0x0000000141D21790
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x0000000140051170
void sub_0000000140051170()
{
    sub_000000014005CDA0(g_0000000141D21790, g_0000000141717684, 5);
    atexit(sub_00000001415D0BB0);
}
