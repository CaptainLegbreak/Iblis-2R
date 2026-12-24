// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153E780();   // 0x000000014153E780

// 0x000000014004EE50
void sub_000000014004EE50()
{
    atexit(sub_000000014153E780);
}
