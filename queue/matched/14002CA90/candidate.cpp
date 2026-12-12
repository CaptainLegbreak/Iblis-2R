// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415AD370();   // 0x00000001415AD370

// 0x000000014002CA90
void sub_000000014002CA90()
{
    atexit(sub_00000001415AD370);
}
