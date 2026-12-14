struct Inner_1405A26B0;
void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc); // 0x0000000140088E90

struct Tail_140C11020
{
    void* _unk[2];
};
void sub_0000000140C17E80(Tail_140C11020* pDst, const Tail_140C11020* pSrc);   // 0x0000000140C17E80

struct OptionalValue_140C11020
{
    long long nValue;
    bool bHasValue;

    void Reset()
    {
        if (bHasValue)
            bHasValue = false;
    }
    void Construct(long long nOther)
    {
        nValue = nOther;
        bHasValue = true;
    }
    OptionalValue_140C11020& operator=(const OptionalValue_140C11020& tOther)
    {
        if (tOther.bHasValue && bHasValue)
        {
            nValue = tOther.nValue;
            return *this;
        }
        OptionalValue_140C11020 tTemp;
        tTemp.bHasValue = tOther.bHasValue;
        if (tOther.bHasValue)
            tTemp.nValue = tOther.nValue;
        if (tTemp.bHasValue)
            Construct(tTemp.nValue);
        else
            Reset();
        return *this;
    }
};

struct Record_140C11020
{
    void* pKey;                         // 0x00
    void* _unk08;                       // 0x08
    int nType;                          // 0x10
    void* tFirst[5];                    // 0x18
    void* tSecond[5];                   // 0x40
    OptionalValue_140C11020 tOptional;  // 0x68
    Tail_140C11020 tTail;               // 0x78
};

// 0x0000000140C11020
Record_140C11020* sub_0000000140C11020(Record_140C11020* pThis, Record_140C11020* pOther)
{
    pThis->pKey = pOther->pKey;
    pThis->nType = pOther->nType;
    sub_0000000140088E90(reinterpret_cast<Inner_1405A26B0*>(pThis->tFirst), reinterpret_cast<Inner_1405A26B0*>(pOther->tFirst));
    sub_0000000140088E90(reinterpret_cast<Inner_1405A26B0*>(pThis->tSecond), reinterpret_cast<Inner_1405A26B0*>(pOther->tSecond));
    pThis->tOptional = pOther->tOptional;
    sub_0000000140C17E80(&pThis->tTail, &pOther->tTail);
    return pThis;
}
