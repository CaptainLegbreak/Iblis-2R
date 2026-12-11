// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D1A80();   // 0x00000001415D1A80
extern char g_0000000141D21AF0[];   // 0x0000000141D21AF0
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x00000001400519E0
void sub_00000001400519E0()
{
    sub_000000014005CDA0(g_0000000141D21AF0, g_0000000141717684, 5);
    atexit(sub_00000001415D1A80);
}
