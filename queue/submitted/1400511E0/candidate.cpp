// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D0C80();   // 0x00000001415D0C80
extern char g_0000000141E59AB8[];   // 0x0000000141E59AB8
extern const char g_000000014178B990[];   // 0x000000014178B990

// 0x00000001400511E0
void sub_00000001400511E0()
{
    sub_000000014005CDA0(g_0000000141E59AB8, g_000000014178B990, 11);
    atexit(sub_00000001415D0C80);
}
