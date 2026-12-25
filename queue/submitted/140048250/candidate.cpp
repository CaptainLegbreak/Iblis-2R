// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141533240();   // 0x0000000141533240

// 0x0000000140048250
void sub_0000000140048250()
{
    atexit(sub_0000000141533240);
}
