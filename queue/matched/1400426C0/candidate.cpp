// Written by port/autogen.py from the disassembly: a dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BC860();   // 0x00000001415BC860

// 0x00000001400426C0
void sub_00000001400426C0()
{
    atexit(sub_00000001415BC860);
}
