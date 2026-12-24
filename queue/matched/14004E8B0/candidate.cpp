// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153DDA0();   // 0x000000014153DDA0

// 0x000000014004E8B0
void sub_000000014004E8B0()
{
    atexit(sub_000000014153DDA0);
}
