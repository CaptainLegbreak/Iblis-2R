// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151F2C0();   // 0x000000014151F2C0

// 0x000000014002CF90
void sub_000000014002CF90()
{
    atexit(sub_000000014151F2C0);
}
