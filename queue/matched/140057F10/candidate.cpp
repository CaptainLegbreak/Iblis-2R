// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154A870();   // 0x000000014154A870

// 0x0000000140057F10
void sub_0000000140057F10()
{
    atexit(sub_000000014154A870);
}
