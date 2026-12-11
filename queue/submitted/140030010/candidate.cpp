// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B0B80();   // 0x00000001415B0B80

// 0x0000000140030010
void sub_0000000140030010()
{
    atexit(sub_00000001415B0B80);
}
