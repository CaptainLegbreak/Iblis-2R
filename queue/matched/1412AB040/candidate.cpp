extern "C" void _mm_pause(void);
extern "C" [[noreturn]] void __cdecl abort();

struct Unk1412AB040
{
    char unk0x00[0x10];
    void* pHandle;                          // 0x10
    void* volatile pPending;                // 0x18
};

// 0x00000001412AB040
void sub_00000001412AB040(Unk1412AB040* pThis)
{
    if (pThis->pHandle)
        abort();
    while (pThis->pPending)
        _mm_pause();
}
