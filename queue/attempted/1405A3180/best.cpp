// Moves another array of 0x58-byte strings into this one: takes the other's owned storage, or moves its elements one by
// one into this array's buffer, allocating a new block when the buffer is too small or not this array's own.
#include <new>

struct AllocatorObject_1405A3180;
struct AllocatorVtbl_1405A3180
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1405A3180* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorObject_1405A3180
{
    AllocatorVtbl_1405A3180* pVtbl;
};
AllocatorObject_1405A3180* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};

struct Array_1405A3180
{
    Inner_14051EDB0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void MoveFrom(Array_1405A3180& tOther);
};

// 0x00000001405A3180
void Array_1405A3180::MoveFrom(Array_1405A3180& tOther)
{
    if (!tOther.bNotOwned)
    {
        pData = tOther.pData;
        bNotOwned = 0;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tOther.nCapacity = 0;
    }
    else
    {
        nSize = 0;
        Inner_14051EDB0* pBegin = tOther.pData;
        Inner_14051EDB0* pEnd = pBegin + tOther.nSize;
        long long nCount = pEnd - pBegin;
        if ((unsigned long long)nCount > nCapacity || !bNotOwned)
        {
            AllocatorObject_1405A3180* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAllocate)(AllocatorObject_1405A3180*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
            pData = static_cast<Inner_14051EDB0*>(pfnAllocate(pAllocator, nCount * sizeof(Inner_14051EDB0), 16));
            nCapacity = nCount;
            bNotOwned = 0;
        }
        Inner_14051EDB0* pOut = pData;
        for (Inner_14051EDB0* pIn = pBegin; pIn != pEnd; ++pOut, ++pIn)
            new (pOut) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(*pIn));
        nSize = nCount;
    }
}
