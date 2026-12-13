struct IObject_14065D120
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12();
    virtual void ReleaseFirst();            // 0x68
    virtual void ReleaseSecond();           // 0x70
};

struct ObjectPair_14065D120
{
    bool bOwnsObjects;                      // 0x00
    IObject_14065D120* pFirst;              // 0x08
    IObject_14065D120* pSecond;             // 0x10

    void Reset()
    {
        IObject_14065D120* pOldFirst = pFirst;
        IObject_14065D120* pOldSecond = pSecond;
        if (bOwnsObjects)
        {
            pFirst = 0;
            pSecond = 0;
            if (pOldSecond)
                pOldSecond->ReleaseSecond();
            if (pOldFirst)
                pOldFirst->ReleaseFirst();
        }
        pFirst = 0;
        pSecond = 0;
    }
};

struct Owner_14065D120
{
    unsigned char pad000[0x180];
    ObjectPair_14065D120 tPair;             // 0x180
};

// Drops the owner's object pair when pObject is its first object, releasing both if the pair owns them.
// 0x000000014065D120
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject)
{
    if (pThis->tPair.pFirst == pObject)
        pThis->tPair.Reset();
}
