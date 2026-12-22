struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct Inner_1405A26B0;

struct Tail_140C11020
{
    void* _unk[2];
};
struct Result_14008DF30;
struct String_140C17E80;
Result_14008DF30* sub_0000000140C17E80(Result_14008DF30* pDst, String_140C17E80* pSrc);   // 0x0000000140C17E80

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
    void* pKey;                        // 0x00
    void* _unk08;                      // 0x08
    int nType;                         // 0x10
    void* tFirst[5];                   // 0x18
    void* tSecond[5];                  // 0x40
    OptionalValue_140C11020 tOptional; // 0x68
    Tail_140C11020 tTail;              // 0x78
};

static __forceinline Record_140C11020* Result(Record_140C11020* pRecord) { return pRecord; }

// Moves a record: the key and type, the two strings, the optional value and the tail.
// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x0000000140C11020
Record_140C11020* sub_0000000140C11020(Record_140C11020* pThis, Record_140C11020* pOther, long long u2_, long long u3_, long long u4_)
{ Record_140C11020*& l_pThis = pThis; Record_140C11020*& l_pOther = pOther;
    l_pThis->pKey = l_pOther->pKey;
    l_pThis->nType = l_pOther->nType;
    ((String_140088E90*)(reinterpret_cast<Inner_1405A26B0*>(l_pThis->tFirst)))->MoveFrom(*(String_140088E90*)(reinterpret_cast<Inner_1405A26B0*>(l_pOther->tFirst)));
    ((String_140088E90*)(reinterpret_cast<Inner_1405A26B0*>(l_pThis->tSecond)))->MoveFrom(*(String_140088E90*)(reinterpret_cast<Inner_1405A26B0*>(l_pOther->tSecond)));
    l_pThis->tOptional = l_pOther->tOptional;
    sub_0000000140C17E80((Result_14008DF30*)&l_pThis->tTail, (String_140C17E80*)&l_pOther->tTail);
    return Result(l_pThis);
}
