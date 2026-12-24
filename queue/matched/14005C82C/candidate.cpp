// Written by port/gen2.py from the disassembly.

void sub_00000001414E0D20(void* pObject);   // 0x00000001414E0D20
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154D470();   // 0x000000014154D470
extern char g_0000000141C76E40[];   // 0x0000000141C76E40

// 0x000000014005C82C
void sub_000000014005C82C()
{
    sub_00000001414E0D20(g_0000000141C76E40);
    atexit(sub_000000014154D470);
}
