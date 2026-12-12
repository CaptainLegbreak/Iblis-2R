// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415AD2B0();   // 0x00000001415AD2B0

// 0x000000014002CA70
void sub_000000014002CA70()
{
    atexit(sub_00000001415AD2B0);
}
