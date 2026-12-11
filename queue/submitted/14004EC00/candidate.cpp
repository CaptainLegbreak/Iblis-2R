// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CC9E0();   // 0x00000001415CC9E0
extern char g_0000000141E58398[];   // 0x0000000141E58398
extern const char g_0000000141717700[];   // 0x0000000141717700

// 0x000000014004EC00
void sub_000000014004EC00()
{
    sub_000000014005CDA0(g_0000000141E58398, g_0000000141717700, 4);
    atexit(sub_00000001415CC9E0);
}
