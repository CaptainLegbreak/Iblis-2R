extern "C" void _mm_pause(void);

struct Unk1407B1590
{
    char unk0x00[0x10];
    void* volatile p10;                     // 0x10
};

// 0x00000001407B1590
void sub_00000001407B1590(Unk1407B1590* pThis)
{
    while (pThis->p10)
        _mm_pause();
}
