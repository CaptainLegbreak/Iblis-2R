// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141546A70();   // 0x0000000141546A70

// 0x0000000140054010
void sub_0000000140054010()
{
    atexit(sub_0000000141546A70);
}
