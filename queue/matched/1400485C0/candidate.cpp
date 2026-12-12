// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C1F00();   // 0x00000001415C1F00
extern char g_0000000141E54E28[];   // 0x0000000141E54E28
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x00000001400485C0
void sub_00000001400485C0()
{
    sub_000000014005CDA0(g_0000000141E54E28, g_00000001415F6C40, 0);
    atexit(sub_00000001415C1F00);
}
