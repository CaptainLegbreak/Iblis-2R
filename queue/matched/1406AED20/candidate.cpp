struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    void* pData[0x5];
};


struct OptionalByte_1406AED20
{
    unsigned char nValue;   // 0x00
    bool bHasValue;         // 0x01
};

struct Record_1406AED20
{
    String_140088E90 tFirst;             // 0x00
    int n28;                            // 0x28
    unsigned char n2C;                  // 0x2C
    unsigned short n2E;                 // 0x2E
    OptionalByte_1406AED20 tOptional;   // 0x30
    String_140088E90 tSecond;            // 0x38
    void* p60;                          // 0x60
    void* p68;                          // 0x68
    unsigned char n70;                  // 0x70
};

inline void AssignOptional_1406AED20(OptionalByte_1406AED20* pDst, const OptionalByte_1406AED20* pSrc)
{
    OptionalByte_1406AED20 tCopy;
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
// 0x00000001406AED20
Record_1406AED20* sub_00000001406AED20(Record_1406AED20* pThis, Record_1406AED20* pOther)
{
    (&pThis->tFirst)->MoveFrom(*(String_140088E90*)(&pOther->tFirst));
    pThis->n28 = pOther->n28;
    pThis->n2C = pOther->n2C;
    pThis->n2E = pOther->n2E;
    AssignOptional_1406AED20(&pThis->tOptional, &pOther->tOptional);
    (&pThis->tSecond)->MoveFrom(*(String_140088E90*)(&pOther->tSecond));
    pThis->p60 = pOther->p60;
    pThis->p68 = pOther->p68;
    pThis->n70 = pOther->n70;
    return pThis;
}
