// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141528A60();   // 0x0000000141528A60

// 0x0000000140039230
void sub_0000000140039230()
{
    atexit(sub_0000000141528A60);
}
