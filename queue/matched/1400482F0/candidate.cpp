// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C1A10();   // 0x00000001415C1A10
extern char g_0000000141E54C70[];   // 0x0000000141E54C70
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x00000001400482F0
void sub_00000001400482F0()
{
    sub_000000014005CDA0(g_0000000141E54C70, g_00000001415F6C40, 0);
    atexit(sub_00000001415C1A10);
}
