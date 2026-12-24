// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153E3D0();   // 0x000000014153E3D0

// 0x000000014004EC30
void sub_000000014004EC30()
{
    atexit(sub_000000014153E3D0);
}
