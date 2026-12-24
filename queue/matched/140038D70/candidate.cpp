// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141528770();   // 0x0000000141528770

// 0x0000000140038D70
void sub_0000000140038D70()
{
    atexit(sub_0000000141528770);
}
