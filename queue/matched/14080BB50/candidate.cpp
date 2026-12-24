#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000003Full;
        aBuffer[0] = 0;
    }
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_14080BB50
{
    Inner_1404B0A80* pBegin;
    Inner_1404B0A80* pEnd;
    Inner_1404B0A80* pCapacity;

    Inner_1404B0A80* EmplaceReallocate(Inner_1404B0A80* pWhere, Inner_1404B0A80&& tValue);   // 0x000000014084E050
};

struct Registry_14080BB50;
struct Delegate_14080BB50
{
    void (*pFn)(void* pInstance, Registry_14080BB50* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of strings: a paged sparse set of entities with one string per entity, and the delegates told when one
// is added.
struct Pool_14080BB50
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14080BB50 tValues;           // 0x38
    Delegate_14080BB50* pBegin;         // 0x50
    Delegate_14080BB50* pEnd;           // 0x58

    Inner_1404B0A80* Emplace(Registry_14080BB50* pRegistry, unsigned int nEntity);
};

void sub_00000001404CAC50(Pool_14080BB50* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds an empty string for nEntity, tells the delegates and returns the new string.
// 0x000000014080BB50
Inner_1404B0A80* Pool_14080BB50::Emplace(Registry_14080BB50* pRegistry, unsigned int nEntity)
{
    {
        Inner_1404B0A80 tNew;
        Vector_14080BB50* v = &tValues;
        if (tValues.pEnd != v->pCapacity)
        {
            ::new ((void*)tValues.pEnd) Inner_1404B0A80(static_cast<Inner_1404B0A80&&>(tNew));
            ++v->pEnd;
        }
        else
            v->EmplaceReallocate(tValues.pEnd, static_cast<Inner_1404B0A80&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_14080BB50* pDelegateEnd = pEnd;
    for (Delegate_14080BB50* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
