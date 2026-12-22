// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415DAAE0();   // 0x00000001415DAAE0
extern char g_0000000141EBD4A0[];   // 0x0000000141EBD4A0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x000000014005A330
void sub_000000014005A330()
{
    sub_000000014005CDA0(g_0000000141EBD4A0, g_00000001415F6C40, 0);
    atexit(sub_00000001415DAAE0);
}
