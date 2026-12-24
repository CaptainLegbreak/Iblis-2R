// Copy-constructs a range of small arrays (three inline 8-byte slots each) into uninitialized storage and returns
// the end of the copies.
#include <new>

struct SmallArray_1407C9EC0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void* aInline[16];                      // 0x18

    SmallArray_1407C9EC0()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 16;
        bNotOwned = 1;
    }
};

struct Array_140510050;
void sub_0000000140510050(Array_140510050* pThis, Array_140510050* pOther);   // 0x0000000140510050

typedef unsigned long long size_t;

// 0x00000001407C9EC0
SmallArray_1407C9EC0* sub_00000001407C9EC0(void* pAllocator, const SmallArray_1407C9EC0* pFirst, const SmallArray_1407C9EC0* pLast, SmallArray_1407C9EC0* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<char*>(pDest);
        do
        {
            new (pDest) SmallArray_1407C9EC0();
            sub_0000000140510050(reinterpret_cast<Array_140510050*>(pDest), (Array_140510050*)(reinterpret_cast<const Array_140510050*>((reinterpret_cast<char*>(pDest) + nDelta))));
            ++pDest;
        } while (reinterpret_cast<const SmallArray_1407C9EC0*>(reinterpret_cast<char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}
