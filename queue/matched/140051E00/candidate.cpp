// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141543B60();   // 0x0000000141543B60

// 0x0000000140051E00
void sub_0000000140051E00()
{
    atexit(sub_0000000141543B60);
}
