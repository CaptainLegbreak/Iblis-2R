// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415495D0();   // 0x00000001415495D0

// 0x00000001400552A0
void sub_00000001400552A0()
{
    atexit(sub_00000001415495D0);
}
