// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141528E20();   // 0x0000000141528E20

// 0x00000001400393D0
void sub_00000001400393D0()
{
    atexit(sub_0000000141528E20);
}
