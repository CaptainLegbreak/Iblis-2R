// Destroys five shared pointers (last member first).
#include <intrin.h>

struct RefCount_1401B1C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1413A6840
{
    void* pObject;                  // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    ~SharedPtr_1413A6840()
    {
        RefCount_1401B1C30* pCount = pRep;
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

struct Object_1413A6840
{
    SharedPtr_1413A6840 tFirst;     // 0x00
    SharedPtr_1413A6840 tSecond;    // 0x10
    SharedPtr_1413A6840 tThird;     // 0x20
    SharedPtr_1413A6840 tFourth;    // 0x30
    SharedPtr_1413A6840 tFifth;     // 0x40

    ~Object_1413A6840();
};

// 0x00000001413A6840
Object_1413A6840::~Object_1413A6840()
{
}
