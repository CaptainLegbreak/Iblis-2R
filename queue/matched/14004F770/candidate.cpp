// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153F790();   // 0x000000014153F790

// 0x000000014004F770
void sub_000000014004F770()
{
    atexit(sub_000000014153F790);
}
