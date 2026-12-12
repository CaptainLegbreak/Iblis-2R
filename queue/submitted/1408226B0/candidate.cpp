extern "C" void _mm_pause(void);

struct Unk1408226B0
{
    char unk0x00[0x10];
    void* volatile p10;                     // 0x10
};

// 0x00000001408226B0
void sub_00000001408226B0(Unk1408226B0* pThis)
{
    while (pThis->p10)
        _mm_pause();
}
