// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154CC80();   // 0x000000014154CC80

// 0x000000014005B880
void sub_000000014005B880()
{
    atexit(sub_000000014154CC80);
}
