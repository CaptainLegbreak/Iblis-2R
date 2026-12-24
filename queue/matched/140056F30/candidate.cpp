// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141549D70();   // 0x0000000141549D70

// 0x0000000140056F30
void sub_0000000140056F30()
{
    atexit(sub_0000000141549D70);
}
