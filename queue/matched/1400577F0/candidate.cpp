// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154A0B0();   // 0x000000014154A0B0

// 0x00000001400577F0
void sub_00000001400577F0()
{
    atexit(sub_000000014154A0B0);
}
