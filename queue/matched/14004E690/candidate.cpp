// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153D9F0();   // 0x000000014153D9F0

// 0x000000014004E690
void sub_000000014004E690()
{
    atexit(sub_000000014153D9F0);
}
