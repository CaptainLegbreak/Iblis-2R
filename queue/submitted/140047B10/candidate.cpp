// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C0C10();   // 0x00000001415C0C10
extern char g_0000000141D1D360[];   // 0x0000000141D1D360
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x0000000140047B10
void sub_0000000140047B10()
{
    sub_000000014005CDA0(g_0000000141D1D360, g_0000000141717684, 5);
    atexit(sub_00000001415C0C10);
}
