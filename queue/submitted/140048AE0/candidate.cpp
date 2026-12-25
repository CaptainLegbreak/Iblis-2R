// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141534240();   // 0x0000000141534240

// 0x0000000140048AE0
void sub_0000000140048AE0()
{
    atexit(sub_0000000141534240);
}
