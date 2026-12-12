// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D61B0();   // 0x00000001415D61B0

// 0x00000001400546A0
void sub_00000001400546A0()
{
    atexit(sub_00000001415D61B0);
}
