// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152EB70();   // 0x000000014152EB70

// 0x0000000140043CF0
void sub_0000000140043CF0()
{
    atexit(sub_000000014152EB70);
}
