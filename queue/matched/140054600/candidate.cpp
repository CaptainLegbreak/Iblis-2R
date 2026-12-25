// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141547BB0();   // 0x0000000141547BB0

// 0x0000000140054600
void sub_0000000140054600()
{
    atexit(sub_0000000141547BB0);
}
