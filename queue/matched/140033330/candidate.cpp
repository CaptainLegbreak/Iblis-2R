// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B2310();   // 0x00000001415B2310
extern char g_00000001419ED0C8[];   // 0x00000001419ED0C8
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x0000000140033330
void sub_0000000140033330()
{
    sub_000000014005CDA0(g_00000001419ED0C8, g_0000000141717684, 5);
    atexit(sub_00000001415B2310);
}
