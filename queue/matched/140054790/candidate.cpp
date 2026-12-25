// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141547F10();   // 0x0000000141547F10

// 0x0000000140054790
void sub_0000000140054790()
{
    atexit(sub_0000000141547F10);
}
