extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct RefCounted_14059CD40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int nUnk08;                                 // 0x08
    long nRefs;                                 // 0x0C
};

struct Element_14059CD40
{
    char aUnk00[0x10];                          // 0x00
    RefCounted_14059CD40* pRef;                 // 0x10
    char aUnk18[0x20];                          // 0x18

    ~Element_14059CD40()
    {
        RefCounted_14059CD40* p = pRef;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct Vector_14059CD40
{
    Element_14059CD40* pBegin;                  // 0x00
    Element_14059CD40* pEnd;                    // 0x08
    Element_14059CD40* pCapacity;               // 0x10

    void Tidy();
};

// 0x000000014059CD40
void Vector_14059CD40::Tidy()
{
    if (pBegin)
    {
        Element_14059CD40* pLast = pEnd;
        for (Element_14059CD40* p = pBegin; p != pLast; ++p)
            p->~Element_14059CD40();
        Element_14059CD40* pFirst = pBegin;
        if (pFirst)
            sub_00000001406DC3E0()->Free(pFirst);
        pBegin = 0;
        pEnd = 0;
        pCapacity = 0;
    }
}
