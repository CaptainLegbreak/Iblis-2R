struct Inner_1405A26B0
{
    void* pData[0xB];
};

void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90

// An optional 64-bit value: assigned, engaged or reset to follow the source.
struct Value_140C52D70
{
    int nFirst;                                      // 0x00
    int nSecond;                                     // 0x04
};

struct Optional_140C52D70
{
    union
    {
        char cEmpty;
        Value_140C52D70 tValue;                      // 0x00
    };
    bool bHasValue;                                  // 0x08

    Optional_140C52D70() {}

    Optional_140C52D70(const Optional_140C52D70& other)
        : bHasValue(other.bHasValue)
    {
        if (bHasValue)
            tValue = other.tValue;
    }

    Optional_140C52D70& operator=(const Optional_140C52D70& other)
    {
        Optional_140C52D70 tOther(other);
        if (tOther.bHasValue && bHasValue)
        {
            tValue = tOther.tValue;
        }
        else if (tOther.bHasValue)
        {
            tValue = tOther.tValue;
            bHasValue = true;
        }
        else if (bHasValue)
        {
            bHasValue = false;
        }
        return *this;
    }
};

struct Object_140C52D70
{
    unsigned long long nHead;                        // 0x000
    Inner_1405A26B0 tInner;                          // 0x008
    char _unk0x60[0xC0];
    Optional_140C52D70 tOption;                      // 0x120
};

// 0x0000000140C52D70
Object_140C52D70* sub_0000000140C52D70(Object_140C52D70* pThis, Object_140C52D70* pOther)
{
    pThis->nHead = pOther->nHead;
    sub_0000000140088E90(&pThis->tInner, &pOther->tInner);
    pThis->tOption = pOther->tOption;
    return pThis;
}
