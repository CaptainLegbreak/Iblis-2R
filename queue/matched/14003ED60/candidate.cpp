// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152B140();   // 0x000000014152B140

// 0x000000014003ED60
void sub_000000014003ED60()
{
    atexit(sub_000000014152B140);
}
