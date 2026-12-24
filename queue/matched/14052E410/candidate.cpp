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

struct RefCounted_14052E410
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int nUnk08;                                 // 0x08
    long nRefs;                                 // 0x0C
};

struct Element_14052E410
{
    char aUnk00[0x10];                          // 0x00
    RefCounted_14052E410* pRef;                 // 0x10
    char aUnk18[0x20];                          // 0x18

    ~Element_14052E410()
    {
        RefCounted_14052E410* p = pRef;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct Vector_14052E410
{
    Element_14052E410* pBegin;                  // 0x00
    Element_14052E410* pEnd;                    // 0x08
    Element_14052E410* pCapacity;               // 0x10

    void Tidy();
};

// 0x000000014052E410
void Vector_14052E410::Tidy()
{
    if (pBegin)
    {
        Element_14052E410* pLast = pEnd;
        for (Element_14052E410* p = pBegin; p != pLast; ++p)
            p->~Element_14052E410();
        Element_14052E410* pFirst = pBegin;
        if (pFirst)
            sub_000000014066C7B0()->Free(pFirst);
        pBegin = 0;
        pEnd = 0;
        pCapacity = 0;
    }
}
