// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141521760();   // 0x0000000141521760

// 0x000000014002F8E0
void sub_000000014002F8E0()
{
    atexit(sub_0000000141521760);
}
