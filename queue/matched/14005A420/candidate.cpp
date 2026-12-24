// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154C3E0();   // 0x000000014154C3E0

// 0x000000014005A420
void sub_000000014005A420()
{
    atexit(sub_000000014154C3E0);
}
