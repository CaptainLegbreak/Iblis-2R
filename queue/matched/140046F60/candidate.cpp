// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BF790();   // 0x00000001415BF790

// 0x0000000140046F60
void sub_0000000140046F60()
{
    atexit(sub_00000001415BF790);
}
