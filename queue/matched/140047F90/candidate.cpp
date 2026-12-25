// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141532D90();   // 0x0000000141532D90

// 0x0000000140047F90
void sub_0000000140047F90()
{
    atexit(sub_0000000141532D90);
}
