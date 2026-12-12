// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D3E80();   // 0x00000001415D3E80
extern char g_0000000141E5AA80[];   // 0x0000000141E5AA80
extern const char g_000000014178B9B0[];   // 0x000000014178B9B0

// 0x00000001400532C0
void sub_00000001400532C0()
{
    sub_000000014005CDA0(g_0000000141E5AA80, g_000000014178B9B0, 12);
    atexit(sub_00000001415D3E80);
}
