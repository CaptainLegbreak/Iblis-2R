// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C0D80();   // 0x00000001415C0D80
extern char g_0000000141E546F8[];   // 0x0000000141E546F8
extern const char g_000000014178B970[];   // 0x000000014178B970

// 0x0000000140047BE0
void sub_0000000140047BE0()
{
    sub_000000014005CDA0(g_0000000141E546F8, g_000000014178B970, 10);
    atexit(sub_00000001415C0D80);
}
