// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C68C0();   // 0x00000001415C68C0
extern char g_0000000141E56250[];   // 0x0000000141E56250
extern const char g_0000000141717700[];   // 0x0000000141717700

// 0x000000014004AFF0
void sub_000000014004AFF0()
{
    sub_000000014005CDA0(g_0000000141E56250, g_0000000141717700, 4);
    atexit(sub_00000001415C68C0);
}
