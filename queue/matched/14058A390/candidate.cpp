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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct RefCount_1401742E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140078490
{
    void* pObject;                  // 0x00
    RefCount_1401742E0* pRep;       // 0x08

    ~SharedPtr_140078490()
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

// A buffer freed through the default allocator.
struct Owned_14058A390
{
    void* pData;

    ~Owned_14058A390()
    {
        void* pMemory = pData;
        if (pMemory)
            GetAllocator()->Free(pMemory);
    }
};

struct Object_14058A390
{
    char a00[0x10];
    SharedPtr_140078490 tFirst;         // 0x10
    SharedPtr_140078490 tSecond;        // 0x20
    char a30[0x08];
    Owned_14058A390 tBuffer;            // 0x38

    ~Object_14058A390();
};

// Destructor: frees the buffer, then drops the two shared references in reverse order.
// 0x000000014058A390
Object_14058A390::~Object_14058A390()
{
}
