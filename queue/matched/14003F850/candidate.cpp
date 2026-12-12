// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BA610();   // 0x00000001415BA610

// 0x000000014003F850
void sub_000000014003F850()
{
    atexit(sub_00000001415BA610);
}
