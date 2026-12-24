// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141525390();   // 0x0000000141525390

// 0x0000000140034280
void sub_0000000140034280()
{
    atexit(sub_0000000141525390);
}
