// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415ADF90();   // 0x00000001415ADF90
extern char g_00000001419D46A8[];   // 0x00000001419D46A8
extern const char g_0000000141717670[];   // 0x0000000141717670

// 0x000000014002D4F0
void sub_000000014002D4F0()
{
    sub_000000014005CDA0(g_00000001419D46A8, g_0000000141717670, 9);
    atexit(sub_00000001415ADF90);
}
