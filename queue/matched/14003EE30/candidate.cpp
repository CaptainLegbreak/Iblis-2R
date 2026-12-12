// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B9910();   // 0x00000001415B9910

// 0x000000014003EE30
void sub_000000014003EE30()
{
    atexit(sub_00000001415B9910);
}
