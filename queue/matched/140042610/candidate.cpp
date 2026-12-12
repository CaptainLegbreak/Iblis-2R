// Written by port/gen2.py from the disassembly.

void sub_000000014085FB50(void* pObject);   // 0x000000014085FB50
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BC7F0();   // 0x00000001415BC7F0
extern char g_0000000141E50510[];   // 0x0000000141E50510

// 0x0000000140042610
void sub_0000000140042610()
{
    sub_000000014085FB50(g_0000000141E50510);
    atexit(sub_00000001415BC7F0);
}
