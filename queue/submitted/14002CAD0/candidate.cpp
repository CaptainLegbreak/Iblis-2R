// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151ED80();   // 0x000000014151ED80

// 0x000000014002CAD0
void sub_000000014002CAD0()
{
    atexit(sub_000000014151ED80);
}
