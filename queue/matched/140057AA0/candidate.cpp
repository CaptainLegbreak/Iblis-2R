// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154A2D0();   // 0x000000014154A2D0

// 0x0000000140057AA0
void sub_0000000140057AA0()
{
    atexit(sub_000000014154A2D0);
}
