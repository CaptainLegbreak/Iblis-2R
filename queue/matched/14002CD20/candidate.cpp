// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151F100();   // 0x000000014151F100

// 0x000000014002CD20
void sub_000000014002CD20()
{
    atexit(sub_000000014151F100);
}
