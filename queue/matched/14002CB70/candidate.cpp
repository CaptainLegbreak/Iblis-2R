// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151EE80();   // 0x000000014151EE80

// 0x000000014002CB70
void sub_000000014002CB70()
{
    atexit(sub_000000014151EE80);
}
