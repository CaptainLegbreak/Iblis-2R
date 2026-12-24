struct Unk140969A70Target
{
    char unk0x00[0x664];
    int nId;                                // 0x664
};

struct Unk140969A70
{
    char unk0x00[0x3A8];
    Unk140969A70Target* pTarget;            // 0x3A8
};

// 0x0000000140969A70
int sub_0000000140969A70(Unk140969A70* pThis, bool* pHasTarget)
{
    Unk140969A70Target* pTarget = pThis->pTarget;
    *pHasTarget = false;
    if (pTarget)
    {
        if (pTarget->nId != 0xFFFF)
            *pHasTarget = true;
    }
    return 0;
}
