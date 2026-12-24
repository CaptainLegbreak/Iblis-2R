// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141525D80();   // 0x0000000141525D80

// 0x0000000140034EB0
void sub_0000000140034EB0()
{
    atexit(sub_0000000141525D80);
}
