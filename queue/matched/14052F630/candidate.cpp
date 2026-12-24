extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct RefCounted_14052F630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int nUnk08;                                 // 0x08
    long nRefs;                                 // 0x0C
};

struct Element_14052F630
{
    char aUnk00[0x50];                          // 0x00
    RefCounted_14052F630* pRef;                 // 0x50
    char aUnk58[0x08];                          // 0x58

    ~Element_14052F630()
    {
        RefCounted_14052F630* p = pRef;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct Vector_14052F630
{
    Element_14052F630* pBegin;                  // 0x00
    Element_14052F630* pEnd;                    // 0x08
    Element_14052F630* pCapacity;               // 0x10

    void Tidy();
};

// 0x000000014052F630
void Vector_14052F630::Tidy()
{
    if (pBegin)
    {
        Element_14052F630* pLast = pEnd;
        for (Element_14052F630* p = pBegin; p != pLast; ++p)
            p->~Element_14052F630();
        Element_14052F630* pFirst = pBegin;
        if (pFirst)
            sub_000000014066C7B0()->Free(pFirst);
        pBegin = 0;
        pEnd = 0;
        pCapacity = 0;
    }
}
