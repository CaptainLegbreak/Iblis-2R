// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141546EF0();   // 0x0000000141546EF0

// 0x0000000140054080
void sub_0000000140054080()
{
    atexit(sub_0000000141546EF0);
}
