#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_14024ECE0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Buffer_14024ECE0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
};
struct Entry_14024ECE0
{
    Buffer_14024ECE0 tFirst;                // 0x00
    Buffer_14024ECE0 tSecond;               // 0x18
};
void sub_000000014024ECE0(Entry_14024ECE0* pFirst, Entry_14024ECE0* pLast);   // 0x000000014024ECE0

struct Array_1402BD5D0
{
    Entry_14024ECE0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_14024ECE0* Begin() { return pData; }
    Entry_14024ECE0* End() { return pData + nSize; }
    __forceinline void Erase(Entry_14024ECE0* pFirst, Entry_14024ECE0* pLast);
    __forceinline void ResizeTo(unsigned long long nNewSize);
};
void sub_00000001402BD5D0(Array_1402BD5D0* pArray, Entry_14024ECE0* pTo);   // 0x00000001402BD5D0

// Drops the entries from pFirst to the end.
__forceinline void Array_1402BD5D0::Erase(Entry_14024ECE0* pFirst, Entry_14024ECE0* pLast)
{
    if (pFirst != pLast)
    {
        sub_000000014024ECE0(pFirst, pLast);
        nSize = pFirst - pData;
    }
}
__forceinline void Array_1402BD5D0::ResizeTo(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        Erase(Begin() + nNewSize, End());
        return;
    }
    if (nNewSize <= nSize)
        return;
    if (nNewSize > nCapacity)
    {
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        if (nGrown < nNewSize)
            nGrown = nNewSize;
        nCapacity = nGrown;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_14024ECE0* pNew = (Entry_14024ECE0*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_14024ECE0), 16);
        sub_00000001402BD5D0(this, pNew);
        pData = pNew;
        bNotOwned = 0;
    }
    for (Entry_14024ECE0 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Entry_14024ECE0();
    nSize = nNewSize;
}

// Sets the array's size to 17 entries: destroys the entries past that, or grows (by half again at least) and adds
// empty ones.
// 0x00000001402BCC00
void sub_00000001402BCC00(Array_1402BD5D0* pArray)
{
    pArray->ResizeTo(17);
}
