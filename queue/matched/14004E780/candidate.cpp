// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CC220();   // 0x00000001415CC220
extern char g_0000000141E58190[];   // 0x0000000141E58190
extern const char g_000000014178B9A0[];   // 0x000000014178B9A0

// 0x000000014004E780
void sub_000000014004E780()
{
    sub_000000014005CDA0(g_0000000141E58190, g_000000014178B9A0, 14);
    atexit(sub_00000001415CC220);
}
