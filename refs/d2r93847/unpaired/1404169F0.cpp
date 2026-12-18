// 0x00000001404169F0  Source/D2Game/Player/PlrMsgCheats.cpp (an instance of blz\vector.h's push_back)
// D2R-only (cheats): a bc vector of 16-byte entries' push_back: when full, reserves one more (inline: the vector.h line 421
// size check, growth by half again of the capacity, the entries moved to a block from the global allocator, the old
// block freed unless it was inline storage, the capacity's top bit), then appends the value.

typedef unsigned long long size_t;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const size_t* pValue, const size_t* pMax);   // 0x0000000140075BF0

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

struct CheatPair
{
    long long nFirst;                                // +0x00
    long long nSecond;                               // +0x08
};

struct CheatPairVector
{
    CheatPair* pData;                                      // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x07FFFFFFFFFFFFFF;
    }

    void Reserve(size_t n)
    {
        if (n > MaxSize())
        {
            if ([&n, this](...) -> bool
                {
#line 421 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                    static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n <= max_size()" };
                    const size_t nMax = MaxSize();
                    return D2_ReportSizeComparison(&site, &n, &nMax);
                }())
                __debugbreak();
        }

        size_t nNewCapacity = n;
        if (nNewCapacity <= this->nCapacity)
        {
            return;
        }

        const size_t nGrown = this->nCapacity + this->nCapacity / 2;
        nNewCapacity = BlzMax(nNewCapacity, nGrown);

        this->nCapacity = nNewCapacity;
        DamageAllocator* pAllocator = FOG_GetAllocator();
        void* (*pfAlloc)(DamageAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
        CheatPair* pData = static_cast<CheatPair*>(pfAlloc(pAllocator, nNewCapacity * sizeof(CheatPair), 0x10));

        CheatPair* pDest = pData;
        CheatPair* pEnd = this->pData + this->nSize;
        for (CheatPair* pSource = this->pData; pSource != pEnd; ++pSource, ++pDest)
        {
            *pDest = *pSource;
        }

        if (!this->bInline)
        {
            CheatPair* pOld = this->pData;
            DamageAllocator* pFreeAllocator = FOG_GetAllocator();
            pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
        }

        this->pData = pData;
        this->bInline = 0;
    }

    CheatPair& PushBack(const CheatPair& tValue);
};

// 0x00000001404169F0
CheatPair& CheatPairVector::PushBack(const CheatPair& tValue)
{
    if (nSize == nCapacity)
    {
        Reserve(nCapacity + 1);
    }

    CheatPair* pDest = &pData[nSize];
    *pDest = tValue;
    ++nSize;
    return *pDest;
}
