#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_1401742E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140172910
{
    void* pObject;                  // 0x00
    RefCount_1401742E0* pRep;       // 0x08

    ~SharedPtr_140172910()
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

struct Buffer_140172910
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10 (negative: not owned)

    ~Buffer_140172910()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140172910
{
    SharedPtr_140172910 tOwner;     // 0x00
    char unk0x10[0x28 - 0x10];
    Buffer_140172910 tFirst;        // 0x28
    char unk0x40[0x70 - 0x40];
    Buffer_140172910 tSecond;       // 0x70
    char unk0x88[0xB8 - 0x88];
    Buffer_140172910 tThird;        // 0xB8
};

// Destroys the object's members: frees its three owned buffers (last first), then drops the shared pointer.
// 0x0000000140172910
void sub_0000000140172910(Object_140172910* pThis)
{
    pThis->~Object_140172910();
}
