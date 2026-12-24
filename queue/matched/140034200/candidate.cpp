// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141525220();   // 0x0000000141525220

// 0x0000000140034200
void sub_0000000140034200()
{
    atexit(sub_0000000141525220);
}
