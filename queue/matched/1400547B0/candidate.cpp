// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141548010();   // 0x0000000141548010

// 0x00000001400547B0
void sub_00000001400547B0()
{
    atexit(sub_0000000141548010);
}
