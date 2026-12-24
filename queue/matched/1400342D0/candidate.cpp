// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415254F0();   // 0x00000001415254F0

// 0x00000001400342D0
void sub_00000001400342D0()
{
    atexit(sub_00000001415254F0);
}
