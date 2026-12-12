// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D4D50();   // 0x00000001415D4D50

// 0x0000000140053CF0
void sub_0000000140053CF0()
{
    atexit(sub_00000001415D4D50);
}
