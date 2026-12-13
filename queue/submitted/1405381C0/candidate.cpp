extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1405381C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Element_1405381C0
{
    char aData00[0x08];     // 0x00
    void* pObject;                  // 0x08
    RefCount_1405381C0* pRep;       // 0x10

    ~Element_1405381C0()
    {
        RefCount_1405381C0* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                    pCount->DeleteThis();
            }
        }
    }
};

// Destroys every 0x18-byte element in [pFirst, pLast), dropping each one's shared reference at 0x10.
// 0x00000001405381C0
void sub_00000001405381C0(Element_1405381C0* pFirst, Element_1405381C0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_1405381C0();
    }
}
