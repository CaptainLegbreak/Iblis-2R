// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D39B0();   // 0x00000001415D39B0
extern char g_0000000141D222D0[];   // 0x0000000141D222D0
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x0000000140053010
void sub_0000000140053010()
{
    sub_000000014005CDA0(g_0000000141D222D0, g_0000000141717684, 5);
    atexit(sub_00000001415D39B0);
}
