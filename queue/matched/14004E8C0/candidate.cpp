// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153DDE0();   // 0x000000014153DDE0

// 0x000000014004E8C0
void sub_000000014004E8C0()
{
    atexit(sub_000000014153DDE0);
}
