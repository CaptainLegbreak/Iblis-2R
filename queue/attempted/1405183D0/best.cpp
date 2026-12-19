// 0x00000001405183D0  swaps two byte arrays that may sit in storage they do not own: owned blocks trade pointers,
// otherwise the contents move across and whichever side lacks room takes a new block.

struct ByteArray_1405183D0
{
    unsigned char* pData;                       // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

template <class T>
static __forceinline void Swap_1405183D0(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

static __forceinline unsigned char* Allocate_1405183D0(unsigned long long nCount)
{
    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return static_cast<unsigned char*>(pfAlloc(pAllocator, nCount, 16));
}

static __forceinline unsigned char* Copy_1405183D0(const unsigned char* pFirst, const unsigned char* pLast, unsigned char* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

// 0x00000001405183D0
void sub_00000001405183D0(ByteArray_1405183D0* pA, ByteArray_1405183D0* pB)
{
    if (!pA->bNotOwned && !pB->bNotOwned)
    {
        Swap_1405183D0(pA->pData, pB->pData);
        Swap_1405183D0(pA->nCount, pB->nCount);
        const unsigned long long nCapacity = pA->nCapacity;
        pA->nCapacity = pB->nCapacity;
        pB->nCapacity = nCapacity;
        return;
    }
    ByteArray_1405183D0* pLarge = pB->nCount > pA->nCount ? pB : pA;
    ByteArray_1405183D0* pSmall = pB->nCount > pA->nCount ? pA : pB;
    if (pA->nCount <= pB->nCapacity && pB->nCount <= pA->nCapacity)
    {
        unsigned char* pLeft = pSmall->pData;
        unsigned char* pRight = pLarge->pData;
        for (unsigned char* pEnd = pSmall->pData + pSmall->nCount; pLeft != pEnd; ++pLeft, ++pRight)
            Swap_1405183D0(*pLeft, *pRight);
        Copy_1405183D0(pRight, pLarge->pData + pLarge->nCount, pSmall->pData + pSmall->nCount);
    }
    else if (pLarge->bNotOwned)
    {
        unsigned char* pNew = Allocate_1405183D0(pLarge->nCount);
        Copy_1405183D0(pLarge->pData, pLarge->pData + pLarge->nCount, pNew);
        Copy_1405183D0(pSmall->pData, pSmall->pData + pSmall->nCount, pLarge->pData);
        if (!pSmall->bNotOwned)
        {
            unsigned char* pOld = pSmall->pData;
            DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
            pAllocator->pVTable->pfFree(pAllocator, pOld);
        }
        pSmall->bNotOwned = 0;
        pSmall->pData = pNew;
        pSmall->nCapacity = pLarge->nCount;
    }
    else
    {
        unsigned char* pNew = Allocate_1405183D0(pSmall->nCount);
        Copy_1405183D0(pSmall->pData, pSmall->pData + pSmall->nCount, pNew);
        pSmall->bNotOwned = 0;
        pSmall->pData = pLarge->pData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nCount;
    }
    const unsigned long long nCount = pB->nCount;
    pB->nCount = pA->nCount;
    pA->nCount = nCount;
}
