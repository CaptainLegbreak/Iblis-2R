// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141538CA0();   // 0x0000000141538CA0

// 0x000000014004B590
void sub_000000014004B590()
{
    atexit(sub_0000000141538CA0);
}
