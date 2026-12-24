// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141537E10();   // 0x0000000141537E10

// 0x000000014004AD80
void sub_000000014004AD80()
{
    atexit(sub_0000000141537E10);
}
