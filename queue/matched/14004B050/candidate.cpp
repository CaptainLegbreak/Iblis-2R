// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C6980();   // 0x00000001415C6980

// 0x000000014004B050
void sub_000000014004B050()
{
    atexit(sub_00000001415C6980);
}
