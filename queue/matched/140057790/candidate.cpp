// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154A050();   // 0x000000014154A050

// 0x0000000140057790
void sub_0000000140057790()
{
    atexit(sub_000000014154A050);
}
