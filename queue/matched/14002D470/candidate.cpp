// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151FA30();   // 0x000000014151FA30

// 0x000000014002D470
void sub_000000014002D470()
{
    atexit(sub_000000014151FA30);
}
