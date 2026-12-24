// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141527BA0();   // 0x0000000141527BA0

// 0x00000001400385C0
void sub_00000001400385C0()
{
    atexit(sub_0000000141527BA0);
}
