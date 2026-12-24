// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152BBF0();   // 0x000000014152BBF0

// 0x000000014003F510
void sub_000000014003F510()
{
    atexit(sub_000000014152BBF0);
}
