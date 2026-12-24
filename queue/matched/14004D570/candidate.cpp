// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153C4C0();   // 0x000000014153C4C0

// 0x000000014004D570
void sub_000000014004D570()
{
    atexit(sub_000000014153C4C0);
}
