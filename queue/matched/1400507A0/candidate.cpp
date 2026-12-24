// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415413F0();   // 0x00000001415413F0

// 0x00000001400507A0
void sub_00000001400507A0()
{
    atexit(sub_00000001415413F0);
}
