// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151F820();   // 0x000000014151F820

// 0x000000014002D380
void sub_000000014002D380()
{
    atexit(sub_000000014151F820);
}
