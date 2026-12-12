struct Unk14094B4D0Inner
{
    char unk0x00[0x08];
    void* p08;                              // 0x08
};

struct Unk14094B4D0
{
    char unk0x00[0x08];
    Unk14094B4D0Inner* p08;                    // 0x08
};

void sub_0000000140EFD3C0(void* p, int nFlags);   // 0x0000000140EFD3C0

// 0x000000014094B4D0
bool sub_000000014094B4D0(Unk14094B4D0* pThis)
{
    sub_0000000140EFD3C0(pThis->p08->p08, 0x10);
    return true;
}
