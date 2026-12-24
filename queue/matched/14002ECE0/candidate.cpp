// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141520550();   // 0x0000000141520550

// 0x000000014002ECE0
void sub_000000014002ECE0()
{
    atexit(sub_0000000141520550);
}
