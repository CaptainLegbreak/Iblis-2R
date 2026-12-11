// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C3460();   // 0x00000001415C3460
extern char g_0000000141E55210[];   // 0x0000000141E55210
extern const char g_000000014171CE8C[];   // 0x000000014171CE8C

// 0x0000000140049100
void sub_0000000140049100()
{
    sub_000000014005CDA0(g_0000000141E55210, g_000000014171CE8C, 5);
    atexit(sub_00000001415C3460);
}
