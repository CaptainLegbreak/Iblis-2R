// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415222A0();   // 0x00000001415222A0

// 0x000000014002FDC0
void sub_000000014002FDC0()
{
    atexit(sub_00000001415222A0);
}
