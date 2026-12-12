// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D8A50();   // 0x00000001415D8A50
extern char g_0000000141EBC110[];   // 0x0000000141EBC110
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x0000000140057B40
void sub_0000000140057B40()
{
    sub_000000014005CDA0(g_0000000141EBC110, g_00000001415F6C40, 0);
    atexit(sub_00000001415D8A50);
}
