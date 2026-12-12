// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D1610();   // 0x00000001415D1610
extern char g_0000000141E59EC8[];   // 0x0000000141E59EC8
extern const char g_000000014178B9A0[];   // 0x000000014178B9A0

// 0x0000000140051750
void sub_0000000140051750()
{
    sub_000000014005CDA0(g_0000000141E59EC8, g_000000014178B9A0, 14);
    atexit(sub_00000001415D1610);
}
