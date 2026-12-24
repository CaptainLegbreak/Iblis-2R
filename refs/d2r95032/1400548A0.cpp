// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D6810();   // 0x00000001415D6810

// 0x00000001400548A0
void sub_00000001400548A0()
{
    atexit(sub_00000001415D6810);
}
