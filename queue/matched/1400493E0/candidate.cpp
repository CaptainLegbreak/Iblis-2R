// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141535410();   // 0x0000000141535410

// 0x00000001400493E0
void sub_00000001400493E0()
{
    atexit(sub_0000000141535410);
}
