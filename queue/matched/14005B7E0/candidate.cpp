// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154CB80();   // 0x000000014154CB80

// 0x000000014005B7E0
void sub_000000014005B7E0()
{
    atexit(sub_000000014154CB80);
}
