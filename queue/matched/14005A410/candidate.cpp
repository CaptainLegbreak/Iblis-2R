// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154C3C0();   // 0x000000014154C3C0

// 0x000000014005A410
void sub_000000014005A410()
{
    atexit(sub_000000014154C3C0);
}
