// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141525300();   // 0x0000000141525300

// 0x0000000140034260
void sub_0000000140034260()
{
    atexit(sub_0000000141525300);
}
