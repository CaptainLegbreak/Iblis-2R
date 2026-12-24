// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151EC40();   // 0x000000014151EC40

// 0x000000014002CA80
void sub_000000014002CA80()
{
    atexit(sub_000000014151EC40);
}
