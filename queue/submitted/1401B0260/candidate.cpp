#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1401B1C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1401B0260
{
    void* pObject;                  // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    ~SharedPtr_1401B0260()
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

struct Buffer_1401B0260
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10 (negative: not owned)

    ~Buffer_1401B0260()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1401B0260
{
    SharedPtr_1401B0260 tOwner;     // 0x00
    char unk0x10[0x28 - 0x10];
    Buffer_1401B0260 tFirst;        // 0x28
    char unk0x40[0x70 - 0x40];
    Buffer_1401B0260 tSecond;       // 0x70
    char unk0x88[0xB8 - 0x88];
    Buffer_1401B0260 tThird;        // 0xB8
};

// Destroys the object's members: frees its three owned buffers (last first), then drops the shared pointer.
// 0x00000001401B0260
void sub_00000001401B0260(Object_1401B0260* pThis)
{
    pThis->~Object_1401B0260();
}
