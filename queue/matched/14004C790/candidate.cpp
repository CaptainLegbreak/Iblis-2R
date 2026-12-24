// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153AC60();   // 0x000000014153AC60

// 0x000000014004C790
void sub_000000014004C790()
{
    atexit(sub_000000014153AC60);
}
