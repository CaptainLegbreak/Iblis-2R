// Destroys five shared pointers (last member first).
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

struct SharedPtr_141317B00
{
    void* pObject;                  // 0x00
    RefCount_1401742E0* pRep;       // 0x08

    ~SharedPtr_141317B00()
    {
        RefCount_1401742E0* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

struct Object_141317B00
{
    SharedPtr_141317B00 tFirst;     // 0x00
    SharedPtr_141317B00 tSecond;    // 0x10
    SharedPtr_141317B00 tThird;     // 0x20
    SharedPtr_141317B00 tFourth;    // 0x30
    SharedPtr_141317B00 tFifth;     // 0x40

    ~Object_141317B00();
};

// 0x0000000141317B00
Object_141317B00::~Object_141317B00()
{
}
