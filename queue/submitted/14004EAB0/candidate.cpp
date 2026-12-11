// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CC7B0();   // 0x00000001415CC7B0
extern char g_0000000141E583E8[];   // 0x0000000141E583E8
extern const char g_000000014178B980[];   // 0x000000014178B980

// 0x000000014004EAB0
void sub_000000014004EAB0()
{
    sub_000000014005CDA0(g_0000000141E583E8, g_000000014178B980, 9);
    atexit(sub_00000001415CC7B0);
}
