// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C7620();   // 0x00000001415C7620
extern char g_0000000141E566B0[];   // 0x0000000141E566B0
extern const char g_000000014178B990[];   // 0x000000014178B990

// 0x000000014004B750
void sub_000000014004B750()
{
    sub_000000014005CDA0(g_0000000141E566B0, g_000000014178B990, 11);
    atexit(sub_00000001415C7620);
}
