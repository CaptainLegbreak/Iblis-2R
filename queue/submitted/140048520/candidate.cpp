// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141533730();   // 0x0000000141533730

// 0x0000000140048520
void sub_0000000140048520()
{
    atexit(sub_0000000141533730);
}
