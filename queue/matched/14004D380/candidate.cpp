// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CA7C0();   // 0x00000001415CA7C0

// 0x000000014004D380
void sub_000000014004D380()
{
    atexit(sub_00000001415CA7C0);
}
