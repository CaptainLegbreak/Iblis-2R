// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415259C0();   // 0x00000001415259C0

// 0x00000001400344B0
void sub_00000001400344B0()
{
    atexit(sub_00000001415259C0);
}
