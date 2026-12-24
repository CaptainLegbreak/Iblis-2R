// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151F410();   // 0x000000014151F410

// 0x000000014002CFD0
void sub_000000014002CFD0()
{
    atexit(sub_000000014151F410);
}
