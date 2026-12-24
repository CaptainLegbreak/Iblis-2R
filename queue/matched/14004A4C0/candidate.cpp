// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141537230();   // 0x0000000141537230

// 0x000000014004A4C0
void sub_000000014004A4C0()
{
    atexit(sub_0000000141537230);
}
