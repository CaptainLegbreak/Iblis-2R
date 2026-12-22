// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B25D0();   // 0x00000001415B25D0
extern char g_00000001419ED398[];   // 0x00000001419ED398
extern const char g_000000014171767C[];   // 0x000000014171767C

// 0x0000000140033400
void sub_0000000140033400()
{
    sub_000000014005CDA0(g_00000001419ED398, g_000000014171767C, 5);
    atexit(sub_00000001415B25D0);
}
