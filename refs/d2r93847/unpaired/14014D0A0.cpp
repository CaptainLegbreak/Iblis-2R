// 0x000000014014D0A0  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller): the callback vector's reserve (0x30-byte entries: a bc::function and an id): the vector.h
// size check (lambda 0x140142A70), growth by half again of the capacity, the entries copied into a block from the
// global allocator (bc::function's copy, 0x140140F40), the old ones destroyed and their block freed unless it was
// inline storage (the capacity's top bit).

typedef unsigned long long size_t;

inline void* operator new(size_t nSize, void* pWhere) noexcept
{
    return pWhere;
}

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct FunctionImpl
{
    virtual void Destroy(int bFree);
};

struct Function
{
    union
    {
        size_t nTaggedPointer;                       // +0x00
        struct
        {
            unsigned char bHeap : 1;                 // +0x00, bit 0
        };
    };
    int aStorage[8];                  // +0x08

    Function() : nTaggedPointer(1)
    {
        for (int i = 0; i < 8; ++i)
        {
            aStorage[i] = 0;
        }
    }

    Function(const Function& tOther) : nTaggedPointer(1)
    {
        CopyFrom(tOther);
    }

    Function(Function&& tOther) : nTaggedPointer(1)
    {
        MoveFrom(tOther);
    }

    Function& operator=(Function&& tOther)
    {
        if (&tOther != this)
        {
            MoveFrom(tOther);
        }

        return *this;
    }

    __forceinline ~Function()
    {
        if (FunctionImpl* pImpl = Impl())
        {
            pImpl->Destroy(0);
            if (bHeap)
            {
                DamageAllocator* pAllocator = FOG_GetAllocator();
                void (*pfFree)(DamageAllocator*, void*) = pAllocator->pVTable->pfFree;
                pfFree(pAllocator, Impl());
            }

            nTaggedPointer = 1;
        }
    }

    __forceinline FunctionImpl* Impl()
    {
        if (bHeap)
        {
            return reinterpret_cast<FunctionImpl*>(nTaggedPointer & ~1ull);
        }

        return reinterpret_cast<FunctionImpl*>(this);
    }

    Function* MoveFrom(Function& tOther);   // 0x000000014013FBB0
    Function* CopyFrom(const Function& tOther);   // 0x0000000140140F40
};

struct ControllerCallback
{
    Function tFunction;                              // +0x00
    size_t nId;                                      // +0x28
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const size_t* pValue, const size_t* pMax);   // 0x0000000140075BF0

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

struct ControllerCallbackVector
{
    ControllerCallback* pData;                       // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x02AAAAAAAAAAAAAA;
    }

    static void CopyRange(ControllerCallback* pFirst, ControllerCallback* pLast, ControllerCallback* pDest)
    {
        for (; pFirst != pLast; ++pFirst, ++pDest)
        {
            new (pDest) ControllerCallback(*pFirst);
        }
    }

    static void DestroyRange(ControllerCallback* pFirst, ControllerCallback* pLast)
    {
        for (; pFirst != pLast; ++pFirst)
        {
            pFirst->~ControllerCallback();
        }
    }

    void Reserve(size_t n);
};

// 0x000000014014D0A0
void ControllerCallbackVector::Reserve(size_t n)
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
    ControllerCallback* pNewData = static_cast<ControllerCallback*>(pfAlloc(pAllocator, nNewCapacity * sizeof(ControllerCallback), 0x10));

    CopyRange(pData, pData + nSize, pNewData);
    DestroyRange(pData, pData + nSize);

    if (!this->bInline)
    {
        ControllerCallback* pOld = pData;
        DamageAllocator* pFreeAllocator = FOG_GetAllocator();
        pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
    }

    this->pData = pNewData;
    this->bInline = 0;
}
