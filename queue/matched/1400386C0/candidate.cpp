// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B64D0();   // 0x00000001415B64D0

// 0x00000001400386C0
void sub_00000001400386C0()
{
    atexit(sub_00000001415B64D0);
}
