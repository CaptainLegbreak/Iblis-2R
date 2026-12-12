// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BA750();   // 0x00000001415BA750

// 0x000000014003F890
void sub_000000014003F890()
{
    atexit(sub_00000001415BA750);
}
