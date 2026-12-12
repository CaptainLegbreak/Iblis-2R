// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B3900();   // 0x00000001415B3900
extern char g_0000000141E15778[];   // 0x0000000141E15778
extern const char g_0000000141732B68[];   // 0x0000000141732B68

// 0x0000000140034380
void sub_0000000140034380()
{
    sub_000000014005CDA0(g_0000000141E15778, g_0000000141732B68, 11);
    atexit(sub_00000001415B3900);
}
