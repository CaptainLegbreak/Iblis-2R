struct Unk14094B510Inner
{
    char unk0x00[0x08];
    void* p08;                              // 0x08
};

struct Unk14094B510
{
    char unk0x00[0x08];
    Unk14094B510Inner* p08;                    // 0x08
};

void sub_0000000140EFD3C0(void* p, int nFlags);   // 0x0000000140EFD3C0

// 0x000000014094B510
bool sub_000000014094B510(Unk14094B510* pThis)
{
    sub_0000000140EFD3C0(pThis->p08->p08, 1);
    return true;
}
