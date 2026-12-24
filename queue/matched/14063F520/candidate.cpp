struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    void* pData[0x5];
};


struct OptionalByte_14063F520
{
    unsigned char nValue;   // 0x00
    bool bHasValue;         // 0x01
};

struct Record_14063F520
{
    String_14007A040 tFirst;             // 0x00
    int n28;                            // 0x28
    unsigned char n2C;                  // 0x2C
    unsigned short n2E;                 // 0x2E
    OptionalByte_14063F520 tOptional;   // 0x30
    String_14007A040 tSecond;            // 0x38
    void* p60;                          // 0x60
    void* p68;                          // 0x68
    unsigned char n70;                  // 0x70
};

inline void AssignOptional_14063F520(OptionalByte_14063F520* pDst, const OptionalByte_14063F520* pSrc)
{
    OptionalByte_14063F520 tCopy;
    tCopy.bHasValue = pSrc->bHasValue;
    if (tCopy.bHasValue)
        tCopy.nValue = pSrc->nValue;
    if (tCopy.bHasValue && pDst->bHasValue)
        pDst->nValue = tCopy.nValue;
    else if (tCopy.bHasValue)
    {
        pDst->nValue = tCopy.nValue;
        pDst->bHasValue = true;
    }
    else if (pDst->bHasValue)
        pDst->bHasValue = false;
}

// Copy assignment.
// 0x000000014063F520
Record_14063F520* sub_000000014063F520(Record_14063F520* pThis, Record_14063F520* pOther)
{
    (&pThis->tFirst)->MoveFrom(*(String_14007A040*)(&pOther->tFirst));
    pThis->n28 = pOther->n28;
    pThis->n2C = pOther->n2C;
    pThis->n2E = pOther->n2E;
    AssignOptional_14063F520(&pThis->tOptional, &pOther->tOptional);
    (&pThis->tSecond)->MoveFrom(*(String_14007A040*)(&pOther->tSecond));
    pThis->p60 = pOther->p60;
    pThis->p68 = pOther->p68;
    pThis->n70 = pOther->n70;
    return pThis;
}
