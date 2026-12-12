// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415DAC00();   // 0x00000001415DAC00

// 0x000000014005A520
void sub_000000014005A520()
{
    atexit(sub_00000001415DAC00);
}
