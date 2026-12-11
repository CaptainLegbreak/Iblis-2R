// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C23A0();   // 0x00000001415C23A0
extern char g_0000000141E54E00[];   // 0x0000000141E54E00
extern const char g_0000000141717700[];   // 0x0000000141717700

// 0x0000000140048860
void sub_0000000140048860()
{
    sub_000000014005CDA0(g_0000000141E54E00, g_0000000141717700, 4);
    atexit(sub_00000001415C23A0);
}
