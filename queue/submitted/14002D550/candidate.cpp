// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415AE010();   // 0x00000001415AE010
extern char g_00000001419D48A8[];   // 0x00000001419D48A8
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x000000014002D550
void sub_000000014002D550()
{
    sub_000000014005CDA0(g_00000001419D48A8, g_0000000141717684, 5);
    atexit(sub_00000001415AE010);
}
