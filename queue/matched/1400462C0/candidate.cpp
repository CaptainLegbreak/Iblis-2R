// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BEAB0();   // 0x00000001415BEAB0
extern char g_0000000141E53908[];   // 0x0000000141E53908
extern const char g_000000014171CE8C[];   // 0x000000014171CE8C

// 0x00000001400462C0
void sub_00000001400462C0()
{
    sub_000000014005CDA0(g_0000000141E53908, g_000000014171CE8C, 5);
    atexit(sub_00000001415BEAB0);
}
