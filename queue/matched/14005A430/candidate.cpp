// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154C430();   // 0x000000014154C430

// 0x000000014005A430
void sub_000000014005A430()
{
    atexit(sub_000000014154C430);
}
