// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141533C80();   // 0x0000000141533C80

// 0x00000001400487C0
void sub_00000001400487C0()
{
    atexit(sub_0000000141533C80);
}
