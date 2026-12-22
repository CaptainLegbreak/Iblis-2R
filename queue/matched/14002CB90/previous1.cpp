// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415AD4F0();   // 0x00000001415AD4F0
extern char g_00000001419D42A8[];   // 0x00000001419D42A8
extern const char g_000000014171767C[];   // 0x000000014171767C

// 0x000000014002CB90
void sub_000000014002CB90()
{
    sub_000000014005CDA0(g_00000001419D42A8, g_000000014171767C, 5);
    atexit(sub_00000001415AD4F0);
}
