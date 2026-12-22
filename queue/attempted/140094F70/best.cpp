#include <new>
struct IAllocator_415AEB00;
typedef void* (*AllocFn_1407D18B0)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
struct IAllocatorVtbl_85FD60
{
    void* pfn00;
    AllocFn_1407D18B0 pAlloc;
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_140095B60;
void sub_0000000140095B60(Inner_140095B60* pThis, Inner_140095B60* pOther);   // 0x0000000140095B60
struct Inner_140095B60
{
    void* p00;
    unsigned long long n08;
    long long n10;
    Inner_140095B60(Inner_140095B60& o) : p00(0), n08(0), n10(0) { sub_0000000140095B60(this, &o); }
};

struct String_000000014005D060
{
    char* pData;
    unsigned long long nSize;
    char _unk0x10[0x8];
    char aBuffer[16];
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

struct Element_140094F70
{
    Inner_140095B60 tFirst;                 // 0x00
    String_000000014005D060 tSecond;        // 0x18
    Element_140094F70(Element_140094F70&& o) : tFirst(o.tFirst), tSecond(static_cast<String_000000014005D060&&>(o.tSecond))
    {
    }
};

struct Array_140094F70
{
    Element_140094F70* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (top bit: not owned)
    Array_140094F70(Array_140094F70&& o);
    void ConstructRange(Element_140094F70* pFirst, Element_140094F70* pLast)
    {
        long long n = pLast - pFirst;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_1407D18B0 pfAlloc = pAllocator->pVtbl->pAlloc;
        Element_140094F70* pDst = static_cast<Element_140094F70*>(pfAlloc(pAllocator, n * sizeof(Element_140094F70), 16));
        pData = pDst;
        nCapacity = n & 0x7FFFFFFFFFFFFFFFll;
        for (; pFirst != pLast; ++pFirst, ++pDst)
            new (pDst) Element_140094F70(static_cast<Element_140094F70&&>(*pFirst));
        nSize = n;
    }
};

// 0x0000000140094F70
Array_140094F70::Array_140094F70(Array_140094F70&& o)
    : pData(0), nSize(0), nCapacity(0)
{
    Element_140094F70* pSrc = o.pData;
    if (o.nCapacity >= 0)
    {
        pData = pSrc;
        nSize = o.nSize;
        nCapacity = o.nCapacity & 0x7FFFFFFFFFFFFFFFll;
        o.nCapacity &= 0x8000000000000000ull;
        o.pData = 0;
        o.nSize = 0;
        return;
    }
    Element_140094F70* pEnd = pSrc + o.nSize;
    long long n = pEnd - pSrc;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_1407D18B0 pfAlloc = pAllocator->pVtbl->pAlloc;
    Element_140094F70* pDst = static_cast<Element_140094F70*>(pfAlloc(pAllocator, n * sizeof(Element_140094F70), 16));
    pData = pDst;
    nCapacity = n & 0x7FFFFFFFFFFFFFFFll;
    for (; pSrc != pEnd; ++pSrc, ++pDst)
        new (pDst) Element_140094F70(static_cast<Element_140094F70&&>(*pSrc));
    nSize = n;
}

