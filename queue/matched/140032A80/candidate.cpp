// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141522E60();   // 0x0000000141522E60

// 0x0000000140032A80
void sub_0000000140032A80()
{
    atexit(sub_0000000141522E60);
}
