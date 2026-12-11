// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B10E0();   // 0x00000001415B10E0

// 0x00000001400329D0
void sub_00000001400329D0()
{
    atexit(sub_00000001415B10E0);
}
