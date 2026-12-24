// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415215C0();   // 0x00000001415215C0

// 0x000000014002F800
void sub_000000014002F800()
{
    atexit(sub_00000001415215C0);
}
