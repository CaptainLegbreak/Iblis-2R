// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B38B0();   // 0x00000001415B38B0
extern char g_0000000141E157A0[];   // 0x0000000141E157A0
extern const char g_0000000141732B58[];   // 0x0000000141732B58

// 0x0000000140034350
void sub_0000000140034350()
{
    sub_000000014005CDA0(g_0000000141E157A0, g_0000000141732B58, 12);
    atexit(sub_00000001415B38B0);
}
