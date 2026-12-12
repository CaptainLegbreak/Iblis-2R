// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415DAC50();   // 0x00000001415DAC50

// 0x000000014005A530
void sub_000000014005A530()
{
    atexit(sub_00000001415DAC50);
}
