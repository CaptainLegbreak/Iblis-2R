// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CED90();   // 0x00000001415CED90
extern char g_0000000141D21040[];   // 0x0000000141D21040
extern const char g_0000000141717670[];   // 0x0000000141717670

// 0x0000000140050030
void sub_0000000140050030()
{
    sub_000000014005CDA0(g_0000000141D21040, g_0000000141717670, 9);
    atexit(sub_00000001415CED90);
}
