// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C51C0();   // 0x00000001415C51C0
extern char g_0000000141E55A98[];   // 0x0000000141E55A98
extern const char g_000000014178B9D0[];   // 0x000000014178B9D0

// 0x000000014004A0D0
void sub_000000014004A0D0()
{
    sub_000000014005CDA0(g_0000000141E55A98, g_000000014178B9D0, 13);
    atexit(sub_00000001415C51C0);
}
