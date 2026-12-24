// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415261F0();   // 0x00000001415261F0

// 0x0000000140035A80
void sub_0000000140035A80()
{
    atexit(sub_00000001415261F0);
}
