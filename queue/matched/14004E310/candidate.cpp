// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153D3C0();   // 0x000000014153D3C0

// 0x000000014004E310
void sub_000000014004E310()
{
    atexit(sub_000000014153D3C0);
}
