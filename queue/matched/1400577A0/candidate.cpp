// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154A060();   // 0x000000014154A060

// 0x00000001400577A0
void sub_00000001400577A0()
{
    atexit(sub_000000014154A060);
}
