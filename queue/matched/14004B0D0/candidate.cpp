// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C6AB0();   // 0x00000001415C6AB0

// 0x000000014004B0D0
void sub_000000014004B0D0()
{
    atexit(sub_00000001415C6AB0);
}
