struct Unk1409C5250Source
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
};

struct Unk1409C5250
{
    char unk0x00[0x10];
    Unk1409C5250Source* pSource;            // 0x10
};

struct Unk1409C5250Desc
{
    char unk0x00[0x08];
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
};

// 0x00000001409C5250
void sub_00000001409C5250(Unk1409C5250* pThis, void* pArg, Unk1409C5250Desc* pDesc)
{
    pDesc->n10 = pThis->pSource->n08;
    pDesc->p08 = pThis->pSource->p00;
    pDesc->n14 = 16;
}
