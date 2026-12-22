// Copy-constructs a range of small arrays (three inline 8-byte slots each) into uninitialized storage and returns
// the end of the copies.
#include <new>

struct SmallArray_140929540
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aInline[16 * 0x40 / 8];   // 0x18: 16 elements of 0x40 bytes

    SmallArray_140929540()
    {
        pData = reinterpret_cast<void**>(aInline);
        nCount = 0;
        nCapacity = 16;
        bNotOwned = 1;
    }
};

struct SmallArray_1405A0CB0;
void sub_00000001405A3500(SmallArray_1405A0CB0* pThis, const SmallArray_1405A0CB0* pOther);   // 0x00000001405A3500

typedef unsigned long long size_t;

// 0x0000000140929540
SmallArray_140929540* sub_0000000140929540(void* pAllocator, const SmallArray_140929540* pFirst, const SmallArray_140929540* pLast, SmallArray_140929540* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<char*>(pDest);
        do
        {
            new (pDest) SmallArray_140929540();
            sub_00000001405A3500(reinterpret_cast<SmallArray_1405A0CB0*>(pDest), reinterpret_cast<const SmallArray_1405A0CB0*>((reinterpret_cast<char*>(pDest) + nDelta)));
            ++pDest;
        } while (reinterpret_cast<const SmallArray_140929540*>(reinterpret_cast<char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}
