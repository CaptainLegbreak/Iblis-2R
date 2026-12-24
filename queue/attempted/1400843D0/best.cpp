#include <new>
struct IAllocator_415AEB00;
typedef void* (*AllocFn_140760970)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
struct IAllocatorVtbl_85FD60
{
    void* pfn00;
    AllocFn_140760970 pAlloc;
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Inner_140085440;
void sub_0000000140085440(Inner_140085440* pThis, Inner_140085440* pOther);   // 0x0000000140085440
struct Inner_140085440
{
    void* p00;
    unsigned long long n08;
    long long n10;
    Inner_140085440(Inner_140085440& o) : p00(0), n08(0), n10(0) { sub_0000000140085440(this, &o); }
};

struct String_000000014005D040
{
    char* pData;
    unsigned long long nSize;
    char _unk0x10[0x8];
    char aBuffer[16];
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

struct Element_1400843D0
{
    Inner_140085440 tFirst;                 // 0x00
    String_000000014005D040 tSecond;        // 0x18
    Element_1400843D0(Element_1400843D0&& o) : tFirst(o.tFirst), tSecond(static_cast<String_000000014005D040&&>(o.tSecond))
    {
    }
};

struct Array_1400843D0
{
    Element_1400843D0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (top bit: not owned)
    Array_1400843D0(Array_1400843D0&& o);
    void ConstructRange(Element_1400843D0* pFirst, Element_1400843D0* pLast)
    {
        long long n = pLast - pFirst;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_140760970 pfAlloc = pAllocator->pVtbl->pAlloc;
        Element_1400843D0* pDst = static_cast<Element_1400843D0*>(pfAlloc(pAllocator, n * sizeof(Element_1400843D0), 16));
        pData = pDst;
        nCapacity = n & 0x7FFFFFFFFFFFFFFFll;
        for (; pFirst != pLast; ++pFirst, ++pDst)
            new (pDst) Element_1400843D0(static_cast<Element_1400843D0&&>(*pFirst));
        nSize = n;
    }
};

// 0x00000001400843D0
Array_1400843D0::Array_1400843D0(Array_1400843D0&& o)
    : pData(0), nSize(0), nCapacity(0)
{
    Element_1400843D0* pSrc = o.pData;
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
    Element_1400843D0* pEnd = pSrc + o.nSize;
    long long n = pEnd - pSrc;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_140760970 pfAlloc = pAllocator->pVtbl->pAlloc;
    Element_1400843D0* pDst = static_cast<Element_1400843D0*>(pfAlloc(pAllocator, n * sizeof(Element_1400843D0), 16));
    pData = pDst;
    nCapacity = n & 0x7FFFFFFFFFFFFFFFll;
    for (; pSrc != pEnd; ++pSrc, ++pDst)
        new (pDst) Element_1400843D0(static_cast<Element_1400843D0&&>(*pSrc));
    nSize = n;
}

