// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C2710();   // 0x00000001415C2710
extern char g_0000000141E55008[];   // 0x0000000141E55008
extern const char g_000000014178B980[];   // 0x000000014178B980

// 0x00000001400489E0
void sub_00000001400489E0()
{
    sub_000000014005CDA0(g_0000000141E55008, g_000000014178B980, 9);
    atexit(sub_00000001415C2710);
}
