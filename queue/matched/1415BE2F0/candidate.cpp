// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x0000000140B233E0
void sub_00000001415B9390();   // 0x0000000141E53760

// 0x00000001415BE2F0
void sub_00000001415BE2F0()
{
    atexit(sub_00000001415B9390);
}
