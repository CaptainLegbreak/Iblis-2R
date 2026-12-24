// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154AB60();   // 0x000000014154AB60

// 0x00000001400580A0
void sub_00000001400580A0()
{
    atexit(sub_000000014154AB60);
}
