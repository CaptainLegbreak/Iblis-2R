// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141548E80();   // 0x0000000141548E80

// 0x0000000140054C30
void sub_0000000140054C30()
{
    atexit(sub_0000000141548E80);
}
