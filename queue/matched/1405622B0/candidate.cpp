#include <new>

typedef unsigned long long size_t;

struct Element_1405622B0;
void sub_0000000140510AA0(Element_1405622B0* pThis, const Element_1405622B0* pOther);   // 0x0000000140510AA0
// iblis: differs element type named per caller; same layout as Holder_14050E9E0
void sub_00000001405288B0(void* pFirst, void* pLast);   // 0x00000001405288B0
// iblis: differs same 0x70-byte element as Element_1405288B0, named per caller

struct Element_1405622B0
{
    char* pData;                        // 0x00
    long long nSize;                    // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x68 - 0x18];          // 0x18
    int nValue;                         // 0x68

    Element_1405622B0(const Element_1405622B0& other)
        : pData(aInline), nSize(0), nCapacity(0x8000000000000004ull)
    {
        sub_0000000140510AA0(this, &other);
        nValue = other.nValue;
    }
};

// Copies the elements of [pFirst, pLast) into uninitialised storage at pDest and returns the end of the copies.
// 0x00000001405622B0
Element_1405622B0* sub_00000001405622B0(void* pAllocator, Element_1405622B0* pFirst, Element_1405622B0* pLast, Element_1405622B0* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        // non-original: the source is read as dest + byte delta (see 0x1405956D0); a two-pointer loop keeps two
        // induction variables where the image has one.
        long long nDelta = (char*)pFirst - (char*)pDest;
        do
        {
            new (pDest) Element_1405622B0(*(Element_1405622B0*)((char*)pDest + nDelta));
            ++pDest;
        } while ((Element_1405622B0*)((char*)pDest + nDelta) != pLast);
    }
    sub_00000001405288B0(pDest, pDest);
    return pDest;
}
