// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415DABD0();   // 0x00000001415DABD0

// 0x000000014005A500
void sub_000000014005A500()
{
    atexit(sub_00000001415DABD0);
}
