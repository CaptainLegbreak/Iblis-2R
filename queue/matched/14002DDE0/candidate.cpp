// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151FE00();   // 0x000000014151FE00

// 0x000000014002DDE0
void sub_000000014002DDE0()
{
    atexit(sub_000000014151FE00);
}
