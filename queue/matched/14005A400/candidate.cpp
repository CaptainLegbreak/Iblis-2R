// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154C3B0();   // 0x000000014154C3B0

// 0x000000014005A400
void sub_000000014005A400()
{
    atexit(sub_000000014154C3B0);
}
