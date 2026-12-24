// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141543E30();   // 0x0000000141543E30

// 0x0000000140051F90
void sub_0000000140051F90()
{
    atexit(sub_0000000141543E30);
}
