// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BA660();   // 0x00000001415BA660

// 0x000000014003F860
void sub_000000014003F860()
{
    atexit(sub_00000001415BA660);
}
