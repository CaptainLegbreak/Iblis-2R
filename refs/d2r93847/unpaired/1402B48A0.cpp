// 0x00000001402B48A0  D2Client (an instance of blz\vector.h's push_back)
// D2R-only (Warlock, client). Appends a copy of a 0x30-byte record (0x1402B4200 copy-constructs it, with the
// vector's empty allocator tag) to a vector of them. The value may lie inside the vector, so its index is taken
// first and it is copied from there after growing. The growth is blz vector's reserve inlined (the shape of the
// verified 0x14059A210): the max_size check through vector.h line 421's message assert (lambda 0x1402B4360),
// grow by half again, and the records relocated into the new block by 0x1402B4690.

typedef unsigned long long size_t;

#include "D2Assert.h"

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

struct D2RRecord48
{
    unsigned char data[0x30];
};

// the vector's allocator, an empty object passed by value
struct D2RRecordAllocator
{
};

struct D2RRecord48Vector;

void sub_00000001402B4690(D2RRecord48Vector* pVector, D2RRecord48* pNewData);   // 0x00000001402B4690
void sub_00000001402B4200_CopyConstruct(D2RRecord48* pRecord, const D2RRecord48* pOther, D2RRecordAllocator tAllocator);   // 0x00000001402B4200

struct D2RRecord48Vector
{
    D2RRecord48* pData;                              // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x02AAAAAAAAAAAAAA;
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
        D2RRecord48* pNewData = static_cast<D2RRecord48*>(pfAlloc(pAllocator, nNewCapacity * sizeof(D2RRecord48), 0x10));
        sub_00000001402B4690(this, pNewData);
        this->bInline = 0;
        this->pData = pNewData;
    }

    void PushBack(const D2RRecord48& tValue);
};

// 0x00000001402B48A0
void D2RRecord48Vector::PushBack(const D2RRecord48& tValue)
{
    const size_t nIndex = &tValue - pData;
    if (nSize == this->nCapacity)
    {
        Reserve(this->nCapacity + 1);
    }

    D2RRecord48* pEnd = &pData[nSize];
    if (nIndex < nSize)
    {
        sub_00000001402B4200_CopyConstruct(pEnd, &pData[nIndex], D2RRecordAllocator());
    }
    else
    {
        sub_00000001402B4200_CopyConstruct(pEnd, &tValue, D2RRecordAllocator());
    }
    ++nSize;
}
