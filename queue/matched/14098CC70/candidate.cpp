struct Range_14098CC70
{
    int nStart;                             // 0x00
    int nLength;                            // 0x04
    int unk0x08;
    int unk0x0C;
    unsigned int nFlags;                    // 0x10
    Range_14098CC70* pOverlap;              // 0x18
    char unk0x20[8];
};

struct Set_14098CC70
{
    unsigned int nCount;                    // 0x00
    unsigned int nActive;                   // 0x04
    Range_14098CC70* pRanges;               // 0x08
    void* unk0x10;
    Range_14098CC70** ppActive;             // 0x18
};

// 0x000000014098CC70
void sub_000000014098CC70(Set_14098CC70* pSet, unsigned int nIndex)
{
    Range_14098CC70* pRange = &pSet->pRanges[nIndex];
    if (nIndex >= pSet->nCount)
        return;
    if (pRange->nFlags & 4)
        return;
    pRange->nFlags |= 4;
    unsigned int nLeft = pSet->nActive;
    Range_14098CC70** ppOther = pSet->ppActive;
    pRange->pOverlap = 0;
    for (; nLeft; nLeft--, ppOther++)
    {
        Range_14098CC70* pOther = *ppOther;
        if (pRange->nStart + pRange->nLength >= pOther->nStart && pOther->nStart + pOther->nLength >= pRange->nStart)
        {
            pRange->pOverlap = pOther;
            break;
        }
    }
    if (pSet->nActive < pSet->nCount)
        pSet->ppActive[pSet->nActive++] = pRange;
}
