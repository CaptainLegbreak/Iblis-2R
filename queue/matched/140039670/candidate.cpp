// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152A730();   // 0x000000014152A730

// 0x0000000140039670
void sub_0000000140039670()
{
    atexit(sub_000000014152A730);
}
