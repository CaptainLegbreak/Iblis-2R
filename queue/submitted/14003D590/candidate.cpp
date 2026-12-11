// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B9790();   // 0x00000001415B9790

// 0x000000014003D590
void sub_000000014003D590()
{
    atexit(sub_00000001415B9790);
}
