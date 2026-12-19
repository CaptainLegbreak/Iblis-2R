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

struct SharedPtr_1400872C0
{
    void* pObject;                  // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    ~SharedPtr_1400872C0()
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

struct Buffer_1400872C0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10 (negative: not owned)

    ~Buffer_1400872C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_1400872C0
{
    void* pVtblOrHeader;            // 0x00
    SharedPtr_1400872C0 tOwner;     // 0x08
    Buffer_1400872C0 tFirst;        // 0x18
    unsigned long long a30[2];      // 0x30
    Buffer_1400872C0 tSecond;       // 0x40
    Buffer_1400872C0 tThird;        // 0x58
};

// Destroys the object's members: frees its three owned buffers (last first), then drops the shared pointer.
// 0x00000001400872C0
void sub_00000001400872C0(Object_1400872C0* pThis)
{
    pThis->~Object_1400872C0();
}
