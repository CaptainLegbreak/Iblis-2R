// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B2290();   // 0x00000001415B2290
extern char g_00000001419ED038[];   // 0x00000001419ED038
extern const char g_0000000141717670[];   // 0x0000000141717670

// 0x00000001400332D0
void sub_00000001400332D0()
{
    sub_000000014005CDA0(g_00000001419ED038, g_0000000141717670, 9);
    atexit(sub_00000001415B2290);
}
