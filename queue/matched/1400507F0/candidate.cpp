// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CFAF0();   // 0x00000001415CFAF0
extern char g_0000000141E59400[];   // 0x0000000141E59400
extern const char g_000000014178B9B0[];   // 0x000000014178B9B0

// 0x00000001400507F0
void sub_00000001400507F0()
{
    sub_000000014005CDA0(g_0000000141E59400, g_000000014178B9B0, 12);
    atexit(sub_00000001415CFAF0);
}
