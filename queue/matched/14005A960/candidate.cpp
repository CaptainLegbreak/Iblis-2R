// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415DB180();   // 0x00000001415DB180

// 0x000000014005A960
void sub_000000014005A960()
{
    atexit(sub_00000001415DB180);
}
