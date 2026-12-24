struct IObject_1405FED20
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12();
    virtual void ReleaseFirst();            // 0x68
    virtual void ReleaseSecond();           // 0x70
};

struct ObjectPair_1405FED20
{
    bool bOwnsObjects;                      // 0x00
    IObject_1405FED20* pFirst;              // 0x08
    IObject_1405FED20* pSecond;             // 0x10

    void Reset()
    {
        IObject_1405FED20* pOldFirst = pFirst;
        IObject_1405FED20* pOldSecond = pSecond;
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

struct Owner_1405FED20
{
    unsigned char pad000[0x180];
    ObjectPair_1405FED20 tPair;             // 0x180
};

struct Manager_1405FED20
{
    char unk0x00[0xD0];
    Owner_1405FED20* pFocus;                // 0xD0
};
extern Manager_1405FED20* g_0000000141E076A8;   // 0x0000000141E076A8
// iblis: differs the same object, under the type this unit uses

// Drops the owner's object pair when pObject is its first object, releasing both if the pair owns them.
// 0x00000001405FED20
void sub_00000001405FED20(IObject_1405FED20* pObject)
{
    Owner_1405FED20* pThis = g_0000000141E076A8->pFocus;
    if (pThis->tPair.pFirst == pObject)
        pThis->tPair.Reset();
}
