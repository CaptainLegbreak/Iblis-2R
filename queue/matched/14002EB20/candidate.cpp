// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415203F0();   // 0x00000001415203F0

// 0x000000014002EB20
void sub_000000014002EB20()
{
    atexit(sub_00000001415203F0);
}
