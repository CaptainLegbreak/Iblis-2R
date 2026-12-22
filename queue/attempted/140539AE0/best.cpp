// Copy-assigns an entry: three plain fields, then the optional 16-byte payload.
struct alignas(16) Payload_140538D70
{
    long long a[2];
};

struct Optional_140538D70
{
    union
    {
        char cEmpty;
        Payload_140538D70 tValue;
    };
    bool bHasValue;

    Optional_140538D70(const Optional_140538D70& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            tValue = tOther.tValue;
    }
    Optional_140538D70& operator=(const Optional_140538D70& tOther)
    {
        if (tOther.bHasValue && bHasValue)
        {
            tValue = tOther.tValue;
            return *this;
        }
        Optional_140538D70 tCopy(tOther);
        if (tCopy.bHasValue)
        {
            tValue = tCopy.tValue;
            bHasValue = true;
        }
        else if (bHasValue)
            bHasValue = false;
        return *this;
    }
};

struct Entry_140538E00
{
    float f00;                    // 0x00
    float a04[2];                 // 0x04
    int n0C;                      // 0x0C
    Optional_140538D70 tOpt;      // 0x10
};

// 0x0000000140539AE0
Entry_140538E00* sub_0000000140539AE0(Entry_140538E00* pDst, const Entry_140538E00* pSrc)
{
    pDst->f00 = pSrc->f00;
    pDst->a04[0] = pSrc->a04[0];
    pDst->a04[1] = pSrc->a04[1];
    pDst->n0C = pSrc->n0C;
    pDst->tOpt = pSrc->tOpt;
    return pDst;
}
