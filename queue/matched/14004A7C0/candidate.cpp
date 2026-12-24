// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141537770();   // 0x0000000141537770

// 0x000000014004A7C0
void sub_000000014004A7C0()
{
    atexit(sub_0000000141537770);
}
