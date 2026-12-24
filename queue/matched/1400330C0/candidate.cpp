// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415239F0();   // 0x00000001415239F0

// 0x00000001400330C0
void sub_00000001400330C0()
{
    atexit(sub_00000001415239F0);
}
