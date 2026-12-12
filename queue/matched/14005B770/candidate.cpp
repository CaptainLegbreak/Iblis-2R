// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415DB450();   // 0x00000001415DB450

// 0x000000014005B770
void sub_000000014005B770()
{
    atexit(sub_00000001415DB450);
}
