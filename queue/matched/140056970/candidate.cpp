// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141549B90();   // 0x0000000141549B90

// 0x0000000140056970
void sub_0000000140056970()
{
    atexit(sub_0000000141549B90);
}
