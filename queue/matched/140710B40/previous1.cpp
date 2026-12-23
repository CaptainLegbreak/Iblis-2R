// Copy-constructs a range of small arrays (three inline 8-byte slots each) into uninitialized storage and returns
// the end of the copies.
#include <new>

struct SmallArray_140710B40
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aInline[16 * 0xB8 / 8];   // 0x18: 16 elements of 0xB8 bytes

    SmallArray_140710B40()
    {
        pData = reinterpret_cast<void**>(aInline);
        nCount = 0;
        nCapacity = 16;
        bNotOwned = 1;
    }
};

struct SmallArray_14070EAB0;
void sub_000000014070EED0(SmallArray_14070EAB0* pThis, const SmallArray_14070EAB0* pOther);   // 0x000000014070EED0

typedef unsigned long long size_t;

// 0x0000000140710B40
SmallArray_140710B40* sub_0000000140710B40(void* pAllocator, const SmallArray_140710B40* pFirst, const SmallArray_140710B40* pLast, SmallArray_140710B40* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<char*>(pDest);
        do
        {
            new (pDest) SmallArray_140710B40();
            sub_000000014070EED0(reinterpret_cast<SmallArray_14070EAB0*>(pDest), reinterpret_cast<const SmallArray_14070EAB0*>((reinterpret_cast<char*>(pDest) + nDelta)));
            ++pDest;
        } while (reinterpret_cast<const SmallArray_140710B40*>(reinterpret_cast<char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}
