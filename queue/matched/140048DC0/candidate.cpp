// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141534820();   // 0x0000000141534820

// 0x0000000140048DC0
void sub_0000000140048DC0()
{
    atexit(sub_0000000141534820);
}
