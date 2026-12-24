// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153C990();   // 0x000000014153C990

// 0x000000014004DD40
void sub_000000014004DD40()
{
    atexit(sub_000000014153C990);
}
