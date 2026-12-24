// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152C920();   // 0x000000014152C920

// 0x00000001400401F0
void sub_00000001400401F0()
{
    atexit(sub_000000014152C920);
}
