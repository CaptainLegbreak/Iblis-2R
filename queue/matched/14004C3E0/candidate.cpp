// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C8C10();   // 0x00000001415C8C10
extern char g_0000000141E56D90[];   // 0x0000000141E56D90
extern const char g_000000014178B9C0[];   // 0x000000014178B9C0

// 0x000000014004C3E0
void sub_000000014004C3E0()
{
    sub_000000014005CDA0(g_0000000141E56D90, g_000000014178B9C0, 10);
    atexit(sub_00000001415C8C10);
}
