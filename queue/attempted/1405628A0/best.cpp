#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class Allocator_1405628A0
{
public:
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
Allocator_1405628A0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is seen here as a class with a virtual Alloc in its second slot

struct Shared_1405628A0
{
    void* pVtbl;                        // 0x00
    int nUnknown08;                     // 0x08
    long volatile nRefs;                // 0x0C
};

struct SharedRef_1405628A0
{
    Shared_1405628A0* pShared;          // 0x00

    SharedRef_1405628A0(const SharedRef_1405628A0& other)
        : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefs, 1);
    }
};

struct Vec2_1405628A0
{
    float fX;                           // 0x00
    float fY;                           // 0x04
};

struct Block_1405628A0
{
    float fX;                           // 0x00
    float fY;                           // 0x04
    float fZ;                           // 0x08
    float fW;                           // 0x0C
};

struct Element_1405628A0
{
    int nId;                            // 0x00
    alignas(8) int nValue08;                     // 0x08
    int nValue0C;                       // 0x0C
    int nValue10;                       // 0x10
    int nValue14;                       // 0x14
    Vec2_1405628A0 tValue18;            // 0x18
    int nValue20;                       // 0x20
    int nValue24;                       // 0x24
    int nValue28;                       // 0x28
    int nValue2C;                       // 0x2C
    int nValue30;                       // 0x30
    int nValue34;                       // 0x34
    int nValue38;                       // 0x38
    int nValue3C;                       // 0x3C
    int nValue40;                       // 0x40
    long long nValue48;                 // 0x48
    SharedRef_1405628A0 tRef50;         // 0x50
    int nValue58;                       // 0x58
    int nValue5C;                       // 0x5C
    int nValue60;                       // 0x60
    int nValue64;                       // 0x64
    Vec2_1405628A0 tValue68;            // 0x68
    int nValue70;                       // 0x70
    int nValue74;                       // 0x74
    int nValue78;                       // 0x78
    int nValue7C;                       // 0x7C
    int nValue80;                       // 0x80
    int nValue84;                       // 0x84
    int nValue88;                       // 0x88
    int nValue8C;                       // 0x8C
    int nValue90;                       // 0x90
    long long nValue98;                 // 0x98
    SharedRef_1405628A0 tRefA0;         // 0xA0
    Block_1405628A0 tBlock;             // 0xA8
    int nValueB8;                       // 0xB8
    int nValueBC;                       // 0xBC
};

struct Span_1405628A0
{
    const Element_1405628A0* pData;     // 0x00
    long long nCount;                   // 0x08
};

struct SmallArray_1405628A0
{
    Element_1405628A0* pData;           // 0x00
    long long nSize;                    // 0x08
    unsigned long long nCapacity;       // 0x10, top bit: pData is the inline storage
    char aInline[4 * sizeof(Element_1405628A0)];   // 0x18

    SmallArray_1405628A0(const Span_1405628A0& tSpan);
};

inline Element_1405628A0* UninitCopy_1405628A0(const Element_1405628A0* pFirst, const Element_1405628A0* pLast, Element_1405628A0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Element_1405628A0(*pFirst);
    return pDest;
}

// Builds the array as a copy of the elements of the span, spilling past four elements to the heap.
// 0x00000001405628A0
SmallArray_1405628A0::SmallArray_1405628A0(const Span_1405628A0& tSpan)
    : pData((Element_1405628A0*)aInline), nSize(0), nCapacity(0x8000000000000004ull)
{
    const Element_1405628A0* pFirst = tSpan.pData;
    const Element_1405628A0* pLast = pFirst + tSpan.nCount;
    long long nCount = pLast - pFirst;
    if (nCount == 0)
        return;
    if ((unsigned long long)nCount > 4)
    {
        pData = (Element_1405628A0*)sub_0000000140B3AC60()->Alloc(nCount * sizeof(Element_1405628A0), 16);
        nCapacity = nCount & 0x7fffffffffffffffull;
    }
    UninitCopy_1405628A0(pFirst, pLast, pData);
    nSize = nCount;
}
