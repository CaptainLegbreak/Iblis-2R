// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B3950();   // 0x00000001415B3950
extern char g_0000000141E15750[];   // 0x0000000141E15750
extern const char g_0000000141732B18[];   // 0x0000000141732B18

// 0x00000001400343B0
void sub_00000001400343B0()
{
    sub_000000014005CDA0(g_0000000141E15750, g_0000000141732B18, 13);
    atexit(sub_00000001415B3950);
}
