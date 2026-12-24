// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141527D50();   // 0x0000000141527D50

// 0x0000000140038610
void sub_0000000140038610()
{
    atexit(sub_0000000141527D50);
}
