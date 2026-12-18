// D2R-only: written from the disassembly.

struct Unk_140C0E890
{
    char pad0[0x50];
    char tSub;   // +0x50
};

unsigned char sub_0000000140A74350(void* pThis);   // 0x0000000140A74350
void sub_0000000140C0DB20(void* pSub);   // 0x0000000140C0DB20

// 0x0000000140C0E890
bool sub_0000000140C0E890(Unk_140C0E890* pThis)
{
    if (!sub_0000000140A74350(pThis))
    {
        return false;
    }

    sub_0000000140C0DB20(&pThis->tSub);
    return true;
}
