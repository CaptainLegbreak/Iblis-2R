// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153E2D0();   // 0x000000014153E2D0

// 0x000000014004EB90
void sub_000000014004EB90()
{
    atexit(sub_000000014153E2D0);
}
