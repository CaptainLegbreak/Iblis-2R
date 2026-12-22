// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C1EB0();   // 0x00000001415C1EB0
extern char g_0000000141E54C48[];   // 0x0000000141E54C48
extern const char g_0000000141717700[];   // 0x0000000141717700

// 0x0000000140048590
void sub_0000000140048590()
{
    sub_000000014005CDA0(g_0000000141E54C48, g_0000000141717700, 4);
    atexit(sub_00000001415C1EB0);
}
