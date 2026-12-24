// Copy-assigns an entry: three plain fields, then the optional 16-byte payload.
struct alignas(16) Payload_1404CA4D0
{
    long long a[2];
};

struct Optional_1404CA4D0
{
    union
    {
        char cEmpty;
        Payload_1404CA4D0 tValue;
    };
    bool bHasValue;

    Optional_1404CA4D0(const Optional_1404CA4D0& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            tValue = tOther.tValue;
    }
    Optional_1404CA4D0& operator=(const Optional_1404CA4D0& tOther)
    {
        if (tOther.bHasValue && bHasValue)
        {
            tValue = tOther.tValue;
            return *this;
        }
        Optional_1404CA4D0 tCopy(tOther);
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

struct Entry_1404CA560
{
    float f00;                    // 0x00
    float a04[2];                 // 0x04
    int n0C;                      // 0x0C
    Optional_1404CA4D0 tOpt;      // 0x10
};

// 0x00000001404CB240
Entry_1404CA560* sub_00000001404CB240(Entry_1404CA560* pDst, const Entry_1404CA560* pSrc)
{
    pDst->f00 = pSrc->f00;
    pDst->a04[0] = pSrc->a04[0];
    pDst->a04[1] = pSrc->a04[1];
    pDst->n0C = pSrc->n0C;
    pDst->tOpt = pSrc->tOpt;
    return pDst;
}
