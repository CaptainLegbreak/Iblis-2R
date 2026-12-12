struct Unk1409DC680Target
{
    char unk0x00[0x664];
    int nId;                                // 0x664
};

struct Unk1409DC680
{
    char unk0x00[0x3A8];
    Unk1409DC680Target* pTarget;            // 0x3A8
};

// 0x00000001409DC680
int sub_00000001409DC680(Unk1409DC680* pThis, bool* pHasTarget)
{
    Unk1409DC680Target* pTarget = pThis->pTarget;
    *pHasTarget = false;
    if (pTarget)
    {
        if (pTarget->nId != 0xFFFF)
            *pHasTarget = true;
    }
    return 0;
}
