#include <intrin.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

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

// A buffer freed through the default allocator.
struct Owned_1405F91C0
{
    void* pData;

    ~Owned_1405F91C0()
    {
        void* pMemory = pData;
        if (pMemory)
            GetAllocator()->Free(pMemory);
    }
};

struct Object_1405F91C0
{
    char a00[0x10];
    SharedPtr_1400872C0 tFirst;         // 0x10
    SharedPtr_1400872C0 tSecond;        // 0x20
    char a30[0x08];
    Owned_1405F91C0 tBuffer;            // 0x38

    ~Object_1405F91C0();
};

// Destructor: frees the buffer, then drops the two shared references in reverse order.
// 0x00000001405F91C0
Object_1405F91C0::~Object_1405F91C0()
{
}
