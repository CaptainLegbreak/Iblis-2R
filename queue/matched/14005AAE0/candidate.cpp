// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154C9C0();   // 0x000000014154C9C0

// 0x000000014005AAE0
void sub_000000014005AAE0()
{
    atexit(sub_000000014154C9C0);
}
