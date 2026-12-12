struct Unk1409F4500Source
{
    char unk0x00[0x1EC];
    int nStart;                             // 0x1EC
    int nEnd;                               // 0x1F0
    char unk0x1F4[4];
    void* p1F8;                             // 0x1F8
};

struct Unk1409F4500
{
    Unk1409F4500Source* pSource;            // 0x00
    char unk0x08[0x18 - 0x08];
    int nStart;                             // 0x18
    int nLength;                            // 0x1C
    void* p20;                              // 0x20
};

// 0x00000001409F4500
int sub_00000001409F4500(Unk1409F4500* pThis)
{
    Unk1409F4500Source* pSource = pThis->pSource;
    const int nStart = pSource->nStart;
    pThis->nStart = nStart;
    pThis->nLength = pSource->nEnd - nStart;
    pThis->p20 = pSource->p1F8;
    return 0;
}
