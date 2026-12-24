// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152B2A0();   // 0x000000014152B2A0

// 0x000000014003ED90
void sub_000000014003ED90()
{
    atexit(sub_000000014152B2A0);
}
