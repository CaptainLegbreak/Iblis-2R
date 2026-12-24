// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415AD870();   // 0x00000001415AD870

// 0x000000014002CE00
void sub_000000014002CE00()
{
    atexit(sub_00000001415AD870);
}
