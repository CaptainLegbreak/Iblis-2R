// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151EBC0();   // 0x000000014151EBC0

// 0x000000014002CA70
void sub_000000014002CA70()
{
    atexit(sub_000000014151EBC0);
}
