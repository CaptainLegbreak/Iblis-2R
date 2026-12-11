// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CA9F0();   // 0x00000001415CA9F0
extern char g_0000000141E57970[];   // 0x0000000141E57970
extern const char g_000000014178B980[];   // 0x000000014178B980

// 0x000000014004D4C0
void sub_000000014004D4C0()
{
    sub_000000014005CDA0(g_0000000141E57970, g_000000014178B980, 9);
    atexit(sub_00000001415CA9F0);
}
