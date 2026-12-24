// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415422C0();   // 0x00000001415422C0

// 0x0000000140051010
void sub_0000000140051010()
{
    atexit(sub_00000001415422C0);
}
