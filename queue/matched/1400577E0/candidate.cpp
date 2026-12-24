// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154A0A0();   // 0x000000014154A0A0

// 0x00000001400577E0
void sub_00000001400577E0()
{
    atexit(sub_000000014154A0A0);
}
