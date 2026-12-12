// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C0E20();   // 0x00000001415C0E20
extern char g_0000000141E545E0[];   // 0x0000000141E545E0
extern const char g_000000014171CE8C[];   // 0x000000014171CE8C

// 0x0000000140047C40
void sub_0000000140047C40()
{
    sub_000000014005CDA0(g_0000000141E545E0, g_000000014171CE8C, 5);
    atexit(sub_00000001415C0E20);
}
