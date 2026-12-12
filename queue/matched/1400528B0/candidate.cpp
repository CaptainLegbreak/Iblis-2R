// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D34C0();   // 0x00000001415D34C0
extern char g_0000000141D22210[];   // 0x0000000141D22210
extern const char g_000000014171767C[];   // 0x000000014171767C

// 0x00000001400528B0
void sub_00000001400528B0()
{
    sub_000000014005CDA0(g_0000000141D22210, g_000000014171767C, 5);
    atexit(sub_00000001415D34C0);
}
