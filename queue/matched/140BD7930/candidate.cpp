struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    void* pData[0xB];
};


// An optional 64-bit value: assigned, engaged or reset to follow the source.
struct Value_140BD7930
{
    int nFirst;                                      // 0x00
    int nSecond;                                     // 0x04
};

struct Optional_140BD7930
{
    union
    {
        char cEmpty;
        Value_140BD7930 tValue;                      // 0x00
    };
    bool bHasValue;                                  // 0x08

    Optional_140BD7930() {}

    Optional_140BD7930(const Optional_140BD7930& other)
        : bHasValue(other.bHasValue)
    {
        if (bHasValue)
            tValue = other.tValue;
    }

    Optional_140BD7930& operator=(const Optional_140BD7930& other)
    {
        Optional_140BD7930 tOther(other);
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

struct Object_140BD7930
{
    unsigned long long nHead;                        // 0x000
    String_14007A040 tInner;                          // 0x008
    char _unk0x60[0xC0];
    Optional_140BD7930 tOption;                      // 0x120
};

// 0x0000000140BD7930
Object_140BD7930* sub_0000000140BD7930(Object_140BD7930* pThis, Object_140BD7930* pOther)
{
    pThis->nHead = pOther->nHead;
    (&pThis->tInner)->MoveFrom(*(String_14007A040*)(&pOther->tInner));
    pThis->tOption = pOther->tOption;
    return pThis;
}
