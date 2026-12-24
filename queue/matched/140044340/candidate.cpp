// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152EFA0();   // 0x000000014152EFA0

// 0x0000000140044340
void sub_0000000140044340()
{
    atexit(sub_000000014152EFA0);
}
