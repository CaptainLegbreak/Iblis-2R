typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Element_1405D0E60;
void sub_000000014057F4B0(Element_1405D0E60* pThis, const Element_1405D0E60* pOther);   // 0x000000014057F4B0
// iblis: differs element type named per caller; same layout as Holder_14057D3F0
void sub_00000001405971E0(void* pFirst, void* pLast);   // 0x00000001405971E0
// iblis: differs same 0x70-byte element as Element_1405971E0, named per caller

struct Element_1405D0E60
{
    char* pData;                        // 0x00
    long long nSize;                    // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x68 - 0x18];          // 0x18
    int nValue;                         // 0x68

    Element_1405D0E60(const Element_1405D0E60& other)
        : pData(aInline), nSize(0), nCapacity(0x8000000000000004ull)
    {
        sub_000000014057F4B0(this, &other);
        nValue = other.nValue;
    }
};

// Copies the elements of [pFirst, pLast) into uninitialised storage at pDest and returns the end of the copies.
// 0x00000001405D0E60
Element_1405D0E60* sub_00000001405D0E60(void* pAllocator, Element_1405D0E60* pFirst, Element_1405D0E60* pLast, Element_1405D0E60* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        // non-original: the source is read as dest + byte delta (see 0x1406045A0); a two-pointer loop keeps two
        // induction variables where the image has one.
        long long nDelta = (char*)pFirst - (char*)pDest;
        do
        {
            new (pDest) Element_1405D0E60(*(Element_1405D0E60*)((char*)pDest + nDelta));
            ++pDest;
        } while ((Element_1405D0E60*)((char*)pDest + nDelta) != pLast);
    }
    sub_00000001405971E0(pDest, pDest);
    return pDest;
}
