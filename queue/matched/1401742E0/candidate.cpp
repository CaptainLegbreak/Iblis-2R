
#include <intrin.h>

struct RefCount_1401742E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Element_1401742E0
{
    void* pObject;                  // 0x00
    RefCount_1401742E0* pRep;       // 0x08
    char aData[0x28 - 0x10];        // 0x10

    ~Element_1401742E0()
    {
        RefCount_1401742E0* pCount = pRep;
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

// Destroys every element in [pFirst, pLast), dropping each one's shared reference.
// 0x00000001401742E0
void sub_00000001401742E0(Element_1401742E0* pFirst, Element_1401742E0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_1401742E0();
    }
}
