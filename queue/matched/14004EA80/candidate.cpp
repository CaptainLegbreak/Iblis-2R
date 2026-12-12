// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CC760();   // 0x00000001415CC760
extern char g_0000000141E582A8[];   // 0x0000000141E582A8
extern const char g_000000014178B990[];   // 0x000000014178B990

// 0x000000014004EA80
void sub_000000014004EA80()
{
    sub_000000014005CDA0(g_0000000141E582A8, g_000000014178B990, 11);
    atexit(sub_00000001415CC760);
}
