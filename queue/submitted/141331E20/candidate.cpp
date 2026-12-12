extern "C" void _mm_pause(void);
extern "C" [[noreturn]] void __cdecl abort();

struct Unk141331E20
{
    char unk0x00[0x10];
    void* pHandle;                          // 0x10
    void* volatile pPending;                // 0x18
};

// 0x0000000141331E20
void sub_0000000141331E20(Unk141331E20* pThis)
{
    if (pThis->pHandle)
        abort();
    while (pThis->pPending)
        _mm_pause();
}
