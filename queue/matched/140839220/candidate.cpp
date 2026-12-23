// Copy-constructs a range of small arrays (three inline 8-byte slots each) into uninitialized storage and returns
// the end of the copies.
#include <new>

struct Array_14057EA60
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void* aInline[3];                       // 0x18

    Array_14057EA60()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 3;
        bNotOwned = 1;
    }
};

void sub_000000014057EA60(Array_14057EA60* pThis, Array_14057EA60* pOther);   // 0x000000014057EA60

typedef unsigned long long size_t;

// 0x0000000140839220
Array_14057EA60* sub_0000000140839220(void* pAllocator, const Array_14057EA60* pFirst, const Array_14057EA60* pLast, Array_14057EA60* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<char*>(pDest);
        do
        {
            new (pDest) Array_14057EA60();
            sub_000000014057EA60(pDest, (Array_14057EA60*)(reinterpret_cast<const Array_14057EA60*>(reinterpret_cast<char*>(pDest) + nDelta)));
            ++pDest;
        } while (reinterpret_cast<const Array_14057EA60*>(reinterpret_cast<char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}
