// Copy-constructs a range of small arrays (three inline 8-byte slots each) into uninitialized storage and returns
// the end of the copies.
#include <new>

struct SmallArray_14083B080
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void* aInline[16];                      // 0x18

    SmallArray_14083B080()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 16;
        bNotOwned = 1;
    }
};

struct SmallArray_140839220;
void sub_000000014057EA60(SmallArray_140839220* pThis, const SmallArray_140839220* pOther);   // 0x000000014057EA60

typedef unsigned long long size_t;

// 0x000000014083B080
SmallArray_14083B080* sub_000000014083B080(void* pAllocator, const SmallArray_14083B080* pFirst, const SmallArray_14083B080* pLast, SmallArray_14083B080* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<char*>(pDest);
        do
        {
            new (pDest) SmallArray_14083B080();
            sub_000000014057EA60(reinterpret_cast<SmallArray_140839220*>(pDest), reinterpret_cast<const SmallArray_140839220*>((reinterpret_cast<char*>(pDest) + nDelta)));
            ++pDest;
        } while (reinterpret_cast<const SmallArray_14083B080*>(reinterpret_cast<char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}
