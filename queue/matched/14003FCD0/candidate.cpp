// A dynamic initializer: stands for the compiler's ??__E symbol of a global set up by a helper, with its
// destructor registered with atexit.
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001407D6F10();   // 0x00000001407D6F10
void sub_000000014152C540();   // 0x000000014152C540

// 0x000000014003FCD0
void sub_000000014003FCD0()
{
    sub_00000001407D6F10();
    atexit(sub_000000014152C540);
}
