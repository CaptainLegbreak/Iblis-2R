// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D1660();   // 0x00000001415D1660
extern char g_0000000141E59E28[];   // 0x0000000141E59E28
extern const char g_000000014178B990[];   // 0x000000014178B990

// 0x0000000140051780
void sub_0000000140051780()
{
    sub_000000014005CDA0(g_0000000141E59E28, g_000000014178B990, 11);
    atexit(sub_00000001415D1660);
}
