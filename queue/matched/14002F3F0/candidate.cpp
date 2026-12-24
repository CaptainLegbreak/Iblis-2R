// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141520D80();   // 0x0000000141520D80

// 0x000000014002F3F0
void sub_000000014002F3F0()
{
    atexit(sub_0000000141520D80);
}
