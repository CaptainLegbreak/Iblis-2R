// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C8E80();   // 0x00000001415C8E80
extern char g_0000000141E56F20[];   // 0x0000000141E56F20
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x000000014004C530
void sub_000000014004C530()
{
    sub_000000014005CDA0(g_0000000141E56F20, g_00000001415F6C40, 0);
    atexit(sub_00000001415C8E80);
}
