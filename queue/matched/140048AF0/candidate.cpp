// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141534280();   // 0x0000000141534280

// 0x0000000140048AF0
void sub_0000000140048AF0()
{
    atexit(sub_0000000141534280);
}
