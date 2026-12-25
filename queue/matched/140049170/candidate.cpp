// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141534F70();   // 0x0000000141534F70

// 0x0000000140049170
void sub_0000000140049170()
{
    atexit(sub_0000000141534F70);
}
