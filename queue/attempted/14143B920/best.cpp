#include <new>
#include "D2R/Allocator.h"
IAllocator* D2_GetAllocator();   // 0x0000000140BB4BD0

struct Element_141439980
{
    char aData[0xC8];
    Element_141439980(Element_141439980&& o);   // 0x0000000141439980
};

struct Array_14143B920
{
    Element_141439980* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (top bit: not owned)
    Array_14143B920(Array_14143B920&& o);
};

// 0x000000014143B920
Array_14143B920::Array_14143B920(Array_14143B920&& o)
    : pData(0), nSize(0), nCapacity(0)
{
    if (o.nCapacity >= 0)
    {
        pData = o.pData;
        nSize = o.nSize;
        nCapacity = o.nCapacity & 0x7FFFFFFFFFFFFFFFll;
        o.nCapacity &= 0x8000000000000000ull;
        o.pData = 0;
        o.nSize = 0;
        return;
    }
    Element_141439980* pSrc = o.pData;
    Element_141439980* pEnd = pSrc + o.nSize;
    long long n = pEnd - pSrc;
    Element_141439980* pDst = static_cast<Element_141439980*>(D2_GetAllocator()->Allocate(n * sizeof(Element_141439980), 16));
    pData = pDst;
    nCapacity = n & 0x7FFFFFFFFFFFFFFFll;
    for (; pSrc != pEnd; ++pSrc, ++pDst)
        new (pDst) Element_141439980(static_cast<Element_141439980&&>(*pSrc));
    nSize = n;
}
