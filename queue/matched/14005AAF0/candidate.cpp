// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154CA10();   // 0x000000014154CA10

// 0x000000014005AAF0
void sub_000000014005AAF0()
{
    atexit(sub_000000014154CA10);
}
