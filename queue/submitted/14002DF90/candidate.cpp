// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415AE5C0();   // 0x00000001415AE5C0
extern char g_00000001419D4AA8[];   // 0x00000001419D4AA8
extern const char g_0000000141717670[];   // 0x0000000141717670

// 0x000000014002DF90
void sub_000000014002DF90()
{
    sub_000000014005CDA0(g_00000001419D4AA8, g_0000000141717670, 9);
    atexit(sub_00000001415AE5C0);
}
