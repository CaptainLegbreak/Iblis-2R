// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141524280();   // 0x0000000141524280

// 0x00000001400333A0
void sub_00000001400333A0()
{
    atexit(sub_0000000141524280);
}
