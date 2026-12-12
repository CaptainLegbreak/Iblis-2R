// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BF090();   // 0x00000001415BF090
extern char g_0000000141E53BE8[];   // 0x0000000141E53BE8
extern const char g_000000014178B9B0[];   // 0x000000014178B9B0

// 0x0000000140046620
void sub_0000000140046620()
{
    sub_000000014005CDA0(g_0000000141E53BE8, g_000000014178B9B0, 12);
    atexit(sub_00000001415BF090);
}
