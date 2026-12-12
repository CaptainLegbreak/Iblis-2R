// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C6420();   // 0x00000001415C6420
extern char g_0000000141E56278[];   // 0x0000000141E56278
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x000000014004AD50
void sub_000000014004AD50()
{
    sub_000000014005CDA0(g_0000000141E56278, g_00000001415F6C40, 0);
    atexit(sub_00000001415C6420);
}
