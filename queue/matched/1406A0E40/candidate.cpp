// Copy-constructs a range of small arrays (three inline 8-byte slots each) into uninitialized storage and returns
// the end of the copies.
#include <new>

struct SmallArray_1406A0E40
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aInline[16 * 0xB8 / 8];   // 0x18: 16 elements of 0xB8 bytes

    SmallArray_1406A0E40()
    {
        pData = reinterpret_cast<void**>(aInline);
        nCount = 0;
        nCapacity = 16;
        bNotOwned = 1;
    }
};

struct Array_14069F1D0;
void sub_000000014069F1D0(Array_14069F1D0* pThis, Array_14069F1D0* pOther);   // 0x000000014069F1D0

typedef unsigned long long size_t;

// 0x00000001406A0E40
SmallArray_1406A0E40* sub_00000001406A0E40(void* pAllocator, const SmallArray_1406A0E40* pFirst, const SmallArray_1406A0E40* pLast, SmallArray_1406A0E40* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<char*>(pDest);
        do
        {
            new (pDest) SmallArray_1406A0E40();
            sub_000000014069F1D0(reinterpret_cast<Array_14069F1D0*>(pDest), (Array_14069F1D0*)(reinterpret_cast<const Array_14069F1D0*>((reinterpret_cast<char*>(pDest) + nDelta))));
            ++pDest;
        } while (reinterpret_cast<const SmallArray_1406A0E40*>(reinterpret_cast<char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}
