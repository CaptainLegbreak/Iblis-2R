struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Inner_140533D80;

struct Tail_140B96360
{
    void* _unk[2];
};
struct Result_140156D70;
struct String_140B9D1B0;
Result_140156D70* sub_0000000140B9D1B0(Result_140156D70* pDst, String_140B9D1B0* pSrc);   // 0x0000000140B9D1B0

struct OptionalValue_140B96360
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
    OptionalValue_140B96360& operator=(const OptionalValue_140B96360& tOther)
    {
        if (tOther.bHasValue && bHasValue)
        {
            nValue = tOther.nValue;
            return *this;
        }
        OptionalValue_140B96360 tTemp;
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

struct Record_140B96360
{
    void* pKey;                        // 0x00
    void* _unk08;                      // 0x08
    int nType;                         // 0x10
    void* tFirst[5];                   // 0x18
    void* tSecond[5];                  // 0x40
    OptionalValue_140B96360 tOptional; // 0x68
    Tail_140B96360 tTail;              // 0x78
};

static __forceinline Record_140B96360* Result(Record_140B96360* pRecord) { return pRecord; }

// Moves a record: the key and type, the two strings, the optional value and the tail.
// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x0000000140B96360
Record_140B96360* sub_0000000140B96360(Record_140B96360* pThis, Record_140B96360* pOther, long long u2_, long long u3_, long long u4_)
{ Record_140B96360*& l_pThis = pThis; Record_140B96360*& l_pOther = pOther;
    l_pThis->pKey = l_pOther->pKey;
    l_pThis->nType = l_pOther->nType;
    ((String_14007A040*)(reinterpret_cast<Inner_140533D80*>(l_pThis->tFirst)))->MoveFrom(*(String_14007A040*)(reinterpret_cast<Inner_140533D80*>(l_pOther->tFirst)));
    ((String_14007A040*)(reinterpret_cast<Inner_140533D80*>(l_pThis->tSecond)))->MoveFrom(*(String_14007A040*)(reinterpret_cast<Inner_140533D80*>(l_pOther->tSecond)));
    l_pThis->tOptional = l_pOther->tOptional;
    sub_0000000140B9D1B0((Result_140156D70*)&l_pThis->tTail, (String_140B9D1B0*)&l_pOther->tTail);
    return Result(l_pThis);
}
