// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415472B0();   // 0x00000001415472B0

// 0x00000001400543F0
void sub_00000001400543F0()
{
    atexit(sub_00000001415472B0);
}
