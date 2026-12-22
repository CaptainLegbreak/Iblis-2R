// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C3F40();   // 0x00000001415C3F40
extern char g_0000000141E55520[];   // 0x0000000141E55520
extern const char g_000000014178B9A0[];   // 0x000000014178B9A0

// 0x0000000140049650
void sub_0000000140049650()
{
    sub_000000014005CDA0(g_0000000141E55520, g_000000014178B9A0, 14);
    atexit(sub_00000001415C3F40);
}
