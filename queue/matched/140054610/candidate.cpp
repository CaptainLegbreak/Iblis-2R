// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D5DB0();   // 0x00000001415D5DB0

// 0x0000000140054610
void sub_0000000140054610()
{
    atexit(sub_00000001415D5DB0);
}
