// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151F9F0();   // 0x000000014151F9F0

// 0x000000014002D460
void sub_000000014002D460()
{
    atexit(sub_000000014151F9F0);
}
