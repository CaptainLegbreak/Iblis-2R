// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C92D0();   // 0x00000001415C92D0
extern char g_0000000141E56F70[];   // 0x0000000141E56F70
extern const char g_000000014178B9C0[];   // 0x000000014178B9C0

// 0x000000014004C7A0
void sub_000000014004C7A0()
{
    sub_000000014005CDA0(g_0000000141E56F70, g_000000014178B9C0, 10);
    atexit(sub_00000001415C92D0);
}
