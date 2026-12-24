// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154D424();   // 0x000000014154D424

// 0x000000014005C820
void sub_000000014005C820()
{
    atexit(sub_000000014154D424);
}
