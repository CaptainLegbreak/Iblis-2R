// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B6F90();   // 0x00000001415B6F90

// 0x0000000140038E40
void sub_0000000140038E40()
{
    atexit(sub_00000001415B6F90);
}
