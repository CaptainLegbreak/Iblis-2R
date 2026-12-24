// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415496E0();   // 0x00000001415496E0

// 0x00000001400552C0
void sub_00000001400552C0()
{
    atexit(sub_00000001415496E0);
}
