// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x0000000140AA9510
void sub_000000014152AC20();   // 0x0000000141D643B0

// 0x000000014152FB50
void sub_000000014152FB50()
{
    atexit(sub_000000014152AC20);
}
