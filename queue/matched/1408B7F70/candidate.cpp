// Copy-constructs a range of small arrays (three inline 8-byte slots each) into uninitialized storage and returns
// the end of the copies.
#include <new>

struct SmallArray_1408B7F70
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aInline[16 * 0x40 / 8];   // 0x18: 16 elements of 0x40 bytes

    SmallArray_1408B7F70()
    {
        pData = reinterpret_cast<void**>(aInline);
        nCount = 0;
        nCapacity = 16;
        bNotOwned = 1;
    }
};

struct SmallArray_140532380;
void sub_0000000140534BD0(SmallArray_140532380* pThis, const SmallArray_140532380* pOther);   // 0x0000000140534BD0

typedef unsigned long long size_t;

// 0x00000001408B7F70
SmallArray_1408B7F70* sub_00000001408B7F70(void* pAllocator, const SmallArray_1408B7F70* pFirst, const SmallArray_1408B7F70* pLast, SmallArray_1408B7F70* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<char*>(pDest);
        do
        {
            new (pDest) SmallArray_1408B7F70();
            sub_0000000140534BD0(reinterpret_cast<SmallArray_140532380*>(pDest), reinterpret_cast<const SmallArray_140532380*>((reinterpret_cast<char*>(pDest) + nDelta)));
            ++pDest;
        } while (reinterpret_cast<const SmallArray_1408B7F70*>(reinterpret_cast<char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}
