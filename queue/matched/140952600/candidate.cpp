struct Unk140952600Source
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
};

struct Unk140952600
{
    char unk0x00[0x10];
    Unk140952600Source* pSource;            // 0x10
};

struct Unk1409C5250Desc
{
    char unk0x00[0x08];
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
};

// 0x0000000140952600
void sub_0000000140952600(Unk140952600* pThis, void* pArg, Unk1409C5250Desc* pDesc)
{
    pDesc->n10 = pThis->pSource->n08;
    pDesc->p08 = pThis->pSource->p00;
    pDesc->n14 = 16;
}
