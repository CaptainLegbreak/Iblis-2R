// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152F9A0();   // 0x000000014152F9A0

// 0x0000000140045680
void sub_0000000140045680()
{
    atexit(sub_000000014152F9A0);
}
