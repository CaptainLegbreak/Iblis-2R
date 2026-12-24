// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141527440();   // 0x0000000141527440

// 0x0000000140037CD0
void sub_0000000140037CD0()
{
    atexit(sub_0000000141527440);
}
