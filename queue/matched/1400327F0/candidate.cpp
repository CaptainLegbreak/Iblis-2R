// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141522960();   // 0x0000000141522960

// 0x00000001400327F0
void sub_00000001400327F0()
{
    atexit(sub_0000000141522960);
}
