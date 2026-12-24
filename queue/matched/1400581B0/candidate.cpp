// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154AD40();   // 0x000000014154AD40

// 0x00000001400581B0
void sub_00000001400581B0()
{
    atexit(sub_000000014154AD40);
}
