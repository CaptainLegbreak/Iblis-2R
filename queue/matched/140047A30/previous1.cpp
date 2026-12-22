// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C0A70();   // 0x00000001415C0A70
extern char g_0000000141E54568[];   // 0x0000000141E54568
extern const char g_0000000141717700[];   // 0x0000000141717700

// 0x0000000140047A30
void sub_0000000140047A30()
{
    sub_000000014005CDA0(g_0000000141E54568, g_0000000141717700, 4);
    atexit(sub_00000001415C0A70);
}
