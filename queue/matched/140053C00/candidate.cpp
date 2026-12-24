// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141546530();   // 0x0000000141546530

// 0x0000000140053C00
void sub_0000000140053C00()
{
    atexit(sub_0000000141546530);
}
