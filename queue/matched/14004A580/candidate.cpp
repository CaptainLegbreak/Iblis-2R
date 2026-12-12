// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C5A10();   // 0x00000001415C5A10
extern char g_0000000141E55EA8[];   // 0x0000000141E55EA8
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x000000014004A580
void sub_000000014004A580()
{
    sub_000000014005CDA0(g_0000000141E55EA8, g_00000001415F6C40, 0);
    atexit(sub_00000001415C5A10);
}
