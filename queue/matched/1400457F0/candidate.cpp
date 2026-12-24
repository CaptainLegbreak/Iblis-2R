// Written by port/gen2.py from the disassembly.

void sub_00000001414B9BF4(void* pObject);   // 0x00000001414B9BF4
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152FB90();   // 0x000000014152FB90
extern char g_0000000141D64518[];   // 0x0000000141D64518

// 0x00000001400457F0
void sub_00000001400457F0()
{
    sub_00000001414B9BF4(g_0000000141D64518);
    atexit(sub_000000014152FB90);
}
