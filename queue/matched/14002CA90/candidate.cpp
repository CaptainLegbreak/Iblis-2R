// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151EC80();   // 0x000000014151EC80

// 0x000000014002CA90
void sub_000000014002CA90()
{
    atexit(sub_000000014151EC80);
}
